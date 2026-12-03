#include "TaskScheduler.h"

#include <algorithm>
#include <cctype>
#include <iterator>

namespace {

bool isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

std::string toLowerCopy(const std::string& input) {
    std::string lower = input;
    std::transform(lower.begin(), lower.end(), lower.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return lower;
}

std::string trimCopy(const std::string& input) {
    std::size_t first = 0;
    while (first < input.size() && std::isspace(static_cast<unsigned char>(input[first])) != 0) {
        ++first;
    }
    std::size_t last = input.size();
    while (last > first && std::isspace(static_cast<unsigned char>(input[last - 1])) != 0) {
        --last;
    }
    return input.substr(first, last - first);
}

} // namespace

TaskScheduler::TaskScheduler() : nextId_(1) {}

int TaskScheduler::addTask(const std::string& title, int priority, const std::string& deadline) {
    const std::string cleanTitle = trimCopy(title);
    if (cleanTitle.empty() || !isValidPriority(priority) || !isValidDeadline(deadline)) {
        return -1;
    }

    const int assignedId = nextId_++;
    Task newTask(assignedId, cleanTitle, priority, deadline, TaskStatus::Pending);

    // O(1) average-time insertion into hash map
    taskMap_[assignedId] = newTask;
    // O(log n) insertion into max-heap priority queue
    priorityQueue_.push(newTask);

    return assignedId;
}

void TaskScheduler::pruneCompletedTop() {
    // Lazy deletion: discard stale queue entries whose status in taskMap_ is no longer Pending.
    while (!priorityQueue_.empty()) {
        const Task& candidate = priorityQueue_.top();
        const auto it = taskMap_.find(candidate.id);
        if (it == taskMap_.end() || it->second.status != TaskStatus::Pending) {
            priorityQueue_.pop();
        } else {
            break;
        }
    }
}

bool TaskScheduler::processHighestPriorityTask(Task& processedTask) {
    pruneCompletedTop();
    if (priorityQueue_.empty()) {
        return false;
    }

    // O(log n) extraction of highest-priority pending task
    const Task topTask = priorityQueue_.top();
    priorityQueue_.pop();

    // O(1) average-time lookup and status update by ID
    const auto it = taskMap_.find(topTask.id);
    if (it == taskMap_.end()) {
        return false;
    }

    it->second.status = TaskStatus::Completed;
    processedTask = it->second;
    return true;
}

bool TaskScheduler::peekHighestPriorityTask(Task& topTask) {
    pruneCompletedTop();
    if (priorityQueue_.empty()) {
        return false;
    }

    const auto it = taskMap_.find(priorityQueue_.top().id);
    if (it == taskMap_.end()) {
        return false;
    }
    topTask = it->second;
    return true;
}

bool TaskScheduler::findTaskById(int id, Task& outTask) const {
    const auto it = taskMap_.find(id);
    if (it == taskMap_.end()) {
        return false;
    }
    outTask = it->second;
    return true;
}

bool TaskScheduler::updateTaskStatus(int id, TaskStatus newStatus) {
    const auto it = taskMap_.find(id);
    if (it == taskMap_.end()) {
        return false;
    }

    const TaskStatus previousStatus = it->second.status;
    it->second.status = newStatus;

    // Re-enqueue if a previously completed task is reopened as Pending.
    if (previousStatus != TaskStatus::Pending && newStatus == TaskStatus::Pending) {
        priorityQueue_.push(it->second);
    }
    return true;
}

std::vector<Task> TaskScheduler::getAllTasks() const {
    std::vector<Task> tasks;
    tasks.reserve(taskMap_.size());
    for (const auto& entry : taskMap_) {
        tasks.push_back(entry.second);
    }

    std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
        return a.id < b.id;
    });
    return tasks;
}

std::vector<Task> TaskScheduler::getTasksSortedByDeadline() const {
    std::vector<Task> tasks = getAllTasks();

    std::sort(tasks.begin(), tasks.end(), [](const Task& a, const Task& b) {
        if (a.deadline != b.deadline) {
            return a.deadline < b.deadline;
        }
        if (a.priority != b.priority) {
            return a.priority > b.priority;
        }
        return a.id < b.id;
    });
    return tasks;
}

std::vector<Task> TaskScheduler::filterTasksByStatus(TaskStatus status) const {
    const std::vector<Task> allTasks = getTasksSortedByDeadline();
    std::vector<Task> filtered;

    auto predicate = [status](const Task& task) {
        return task.status == status;
    };

    for (auto it = std::find_if(allTasks.begin(), allTasks.end(), predicate);
         it != allTasks.end();
         it = std::find_if(std::next(it), allTasks.end(), predicate)) {
        filtered.push_back(*it);
    }
    return filtered;
}

bool TaskScheduler::findFirstTaskByKeyword(const std::string& keyword, Task& outTask) const {
    const std::string cleanKeyword = toLowerCopy(trimCopy(keyword));
    if (cleanKeyword.empty()) {
        return false;
    }

    const std::vector<Task> allTasks = getAllTasks();
    const auto it = std::find_if(allTasks.begin(), allTasks.end(), [&cleanKeyword](const Task& task) {
        return toLowerCopy(task.title).find(cleanKeyword) != std::string::npos;
    });

    if (it == allTasks.end()) {
        return false;
    }
    outTask = *it;
    return true;
}

TaskSummary TaskScheduler::getSummary() const {
    const std::vector<Task> allTasks = getAllTasks();

    const std::size_t pendingCount = static_cast<std::size_t>(
        std::count_if(allTasks.begin(), allTasks.end(), [](const Task& task) {
            return task.status == TaskStatus::Pending;
        }));

    const std::size_t completedCount = static_cast<std::size_t>(
        std::count_if(allTasks.begin(), allTasks.end(), [](const Task& task) {
            return task.status == TaskStatus::Completed;
        }));

    const std::size_t highPriorityPendingCount = static_cast<std::size_t>(
        std::count_if(allTasks.begin(), allTasks.end(), [](const Task& task) {
            return task.status == TaskStatus::Pending && task.priority >= 8;
        }));

    return TaskSummary{allTasks.size(), pendingCount, completedCount, highPriorityPendingCount};
}

bool TaskScheduler::isValidPriority(int priority) {
    return priority >= 1 && priority <= 10;
}

bool TaskScheduler::isValidDeadline(const std::string& deadline) {
    if (deadline.size() != 10 || deadline[4] != '-' || deadline[7] != '-') {
        return false;
    }

    for (std::size_t i = 0; i < deadline.size(); ++i) {
        if (i == 4 || i == 7) {
            continue;
        }
        if (std::isdigit(static_cast<unsigned char>(deadline[i])) == 0) {
            return false;
        }
    }

    const int year = std::stoi(deadline.substr(0, 4));
    const int month = std::stoi(deadline.substr(5, 2));
    const int day = std::stoi(deadline.substr(8, 2));

    if (year < 1900 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    static const int daysInMonth[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int maxDay = daysInMonth[month - 1];
    if (month == 2 && isLeapYear(year)) {
        maxDay = 29;
    }

    return day <= maxDay;
}
