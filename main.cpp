#include "TaskScheduler.h"

#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

namespace {

void printDivider(char ch = '-', int width = 76) {
    std::cout << std::string(static_cast<std::size_t>(width), ch) << '\n';
}

void printTaskTable(const std::vector<Task>& tasks, const std::string& heading) {
    std::cout << "\n" << heading << " (" << tasks.size() << "):\n";
    printDivider('-', 76);
    if (tasks.empty()) {
        std::cout << "  No tasks to display.\n";
        printDivider('-', 76);
        return;
    }

    std::cout << std::left
              << std::setw(6) << "ID"
              << std::setw(34) << "Title"
              << std::setw(10) << "Priority"
              << std::setw(14) << "Deadline"
              << std::setw(12) << "Status" << '\n';
    printDivider('-', 76);

    for (const Task& task : tasks) {
        std::string displayTitle = task.title;
        if (displayTitle.size() > 32) {
            displayTitle = displayTitle.substr(0, 29) + "...";
        }
        std::cout << std::left
                  << std::setw(6) << task.id
                  << std::setw(34) << displayTitle
                  << std::setw(10) << task.priority
                  << std::setw(14) << task.deadline
                  << std::setw(12) << taskStatusToString(task.status) << '\n';
    }
    printDivider('-', 76);
}

void printSingleTask(const Task& task) {
    std::cout << "  [ID #" << task.id << "] \"" << task.title
              << "\" | Priority: " << task.priority << "/10"
              << " | Deadline: " << task.deadline
              << " | Status: " << taskStatusToString(task.status) << '\n';
}

void printSummary(const TaskSummary& summary) {
    std::cout << "\nSummary (computed via std::count_if):\n"
              << "  Total Tasks           : " << summary.total << '\n'
              << "  Pending Tasks         : " << summary.pending << '\n'
              << "  Completed Tasks       : " << summary.completed << '\n'
              << "  High-Priority Pending : " << summary.highPriorityPending << " (priority >= 8)\n";
}

bool readLineTrimmed(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    if (!std::getline(std::cin, out)) {
        return false;
    }
    std::size_t start = 0;
    while (start < out.size() && (out[start] == ' ' || out[start] == '\t' || out[start] == '\r')) {
        ++start;
    }
    std::size_t end = out.size();
    while (end > start && (out[end - 1] == ' ' || out[end - 1] == '\t' || out[end - 1] == '\r')) {
        --end;
    }
    out = out.substr(start, end - start);
    return true;
}

bool readInt(const std::string& prompt, int& value) {
    while (true) {
        std::string line;
        if (!readLineTrimmed(prompt, line)) {
            return false;
        }
        std::stringstream ss(line);
        int parsed = 0;
        char extra = '\0';
        if ((ss >> parsed) && !(ss >> extra)) {
            value = parsed;
            return true;
        }
        std::cout << "  Invalid number. Please try again.\n";
    }
}

void runAutomatedDemo(TaskScheduler& scheduler) {
    printDivider('=', 76);
    std::cout << "  TASK SCHEDULER & PRIORITY QUEUE MANAGER - AUTOMATED STL DEMONSTRATION\n";
    printDivider('=', 76);

    // 1. Populate scheduler (inserts into std::unordered_map and std::priority_queue)
    std::cout << "\n[1] Seeding tasks into std::unordered_map (O(1) avg) & std::priority_queue (O(log n))...\n";
    const int id1 = scheduler.addTask("Prepare sprint demo slides", 6, "2026-12-12");
    const int id2 = scheduler.addTask("Fix production memory leak", 10, "2026-12-05");
    const int id3 = scheduler.addTask("Submit internship Task 2 report", 9, "2026-12-06");
    const int id4 = scheduler.addTask("Review backend API PR", 9, "2026-12-04");
    const int id5 = scheduler.addTask("Refactor legacy unit tests", 4, "2026-12-15");
    std::cout << "  Added 5 tasks (IDs: " << id1 << ", " << id2 << ", " << id3
              << ", " << id4 << ", " << id5 << ").\n";

    // 2. Demonstrate std::unordered_map O(1) lookup and status update
    std::cout << "\n[2] Demonstrating std::unordered_map O(1) average lookup & status update:\n";
    Task foundTask;
    if (scheduler.findTaskById(id5, foundTask)) {
        std::cout << "  Lookup by ID #" << id5 << ": ";
        printSingleTask(foundTask);
    }
    if (scheduler.updateTaskStatus(id5, TaskStatus::Completed)) {
        scheduler.findTaskById(id5, foundTask);
        std::cout << "  Updated ID #" << id5 << " status in O(1) avg time: ";
        printSingleTask(foundTask);
    }

    // 3. Demonstrate std::priority_queue with custom comparator (priority + earlier deadline tie-breaker)
    std::cout << "\n[3] Demonstrating std::priority_queue O(log n) extraction (Custom Comparator):\n";
    Task nextTask;
    if (scheduler.peekHighestPriorityTask(nextTask)) {
        std::cout << "  Next highest-priority task in queue: ";
        printSingleTask(nextTask);
    }
    Task processed;
    if (scheduler.processHighestPriorityTask(processed)) {
        std::cout << "  Processed #1 (highest priority=10): ";
        printSingleTask(processed);
    }
    if (scheduler.processHighestPriorityTask(processed)) {
        std::cout << "  Processed #2 (priority=9, earlier deadline 2026-12-04 wins tie-break): ";
        printSingleTask(processed);
    }

    // 4. Demonstrate std::vector + std::sort
    std::cout << "\n[4] Demonstrating std::vector + std::sort (chronological by deadline):\n";
    printTaskTable(scheduler.getTasksSortedByDeadline(), "All Tasks Sorted by Deadline");

    // 5. Demonstrate std::vector + std::find_if and std::count_if
    std::cout << "\n[5] Demonstrating std::vector + std::find_if & std::count_if:\n";
    Task keywordMatch;
    if (scheduler.findFirstTaskByKeyword("internship", keywordMatch)) {
        std::cout << "  First task matching keyword \"internship\" (std::find_if):\n  ";
        printSingleTask(keywordMatch);
    }
    printTaskTable(scheduler.filterTasksByStatus(TaskStatus::Pending),
                   "Pending Tasks Filtered via std::find_if");
    printTaskTable(scheduler.filterTasksByStatus(TaskStatus::Completed),
                   "Completed Tasks Filtered via std::find_if");
    printSummary(scheduler.getSummary());

    std::cout << "\nAutomated STL demonstration complete. Entering interactive mode...\n";
}

void handleAddTask(TaskScheduler& scheduler) {
    std::string title;
    while (true) {
        if (!readLineTrimmed("  Enter task title: ", title)) {
            return;
        }
        if (!title.empty()) {
            break;
        }
        std::cout << "  Title cannot be empty.\n";
    }

    int priority = 0;
    while (true) {
        if (!readInt("  Enter priority (1 = Lowest .. 10 = Highest): ", priority)) {
            return;
        }
        if (TaskScheduler::isValidPriority(priority)) {
            break;
        }
        std::cout << "  Priority must be between 1 and 10.\n";
    }

    std::string deadline;
    while (true) {
        if (!readLineTrimmed("  Enter deadline (YYYY-MM-DD): ", deadline)) {
            return;
        }
        if (TaskScheduler::isValidDeadline(deadline)) {
            break;
        }
        std::cout << "  Invalid date format. Please use YYYY-MM-DD (e.g., 2026-12-20).\n";
    }

    const int assignedId = scheduler.addTask(title, priority, deadline);
    if (assignedId > 0) {
        Task created;
        scheduler.findTaskById(assignedId, created);
        std::cout << "  Task added successfully:\n  ";
        printSingleTask(created);
    } else {
        std::cout << "  Failed to add task due to invalid input.\n";
    }
}

void handleProcessHighestPriority(TaskScheduler& scheduler) {
    Task processed;
    if (scheduler.processHighestPriorityTask(processed)) {
        std::cout << "  Processed highest-priority pending task:\n  ";
        printSingleTask(processed);
    } else {
        std::cout << "  No pending tasks available in the priority queue.\n";
    }
}

void handleSearchById(const TaskScheduler& scheduler) {
    int id = 0;
    if (!readInt("  Enter Task ID to search: ", id)) {
        return;
    }

    Task found;
    if (scheduler.findTaskById(id, found)) {
        std::cout << "  Task found (O(1) std::unordered_map lookup):\n  ";
        printSingleTask(found);
    } else {
        std::cout << "  No task found with ID #" << id << ".\n";
    }
}

void handleListSortedByDeadline(const TaskScheduler& scheduler) {
    printTaskTable(scheduler.getTasksSortedByDeadline(), "All Tasks Sorted by Deadline");
    printSummary(scheduler.getSummary());
}

void handleFilterByStatus(const TaskScheduler& scheduler) {
    int filterChoice = 0;
    std::cout << "  Filter by status:\n"
              << "    1. Pending Tasks\n"
              << "    2. Completed Tasks\n";
    if (!readInt("  Select option (1 or 2): ", filterChoice)) {
        return;
    }

    if (filterChoice == 1) {
        printTaskTable(scheduler.filterTasksByStatus(TaskStatus::Pending), "Pending Tasks");
    } else if (filterChoice == 2) {
        printTaskTable(scheduler.filterTasksByStatus(TaskStatus::Completed), "Completed Tasks");
    } else {
        std::cout << "  Invalid filter option. Choose 1 or 2.\n";
    }
}

void printMenu() {
    std::cout << '\n';
    printDivider('=', 76);
    std::cout << "  INTERACTIVE TASK SCHEDULER MENU\n";
    printDivider('=', 76);
    std::cout << "  1. Add Task\n"
              << "  2. Process Highest-Priority Task\n"
              << "  3. Search Task by ID\n"
              << "  4. List Tasks Sorted by Deadline\n"
              << "  5. Filter Completed/Pending Tasks\n"
              << "  0. Exit\n";
    printDivider('-', 76);
}

void runInteractiveMenu(TaskScheduler& scheduler) {
    while (true) {
        printMenu();
        int choice = -1;
        if (!readInt("Enter choice: ", choice)) {
            std::cout << "\nInput stream closed. Exiting.\n";
            break;
        }

        switch (choice) {
            case 1:
                handleAddTask(scheduler);
                break;
            case 2:
                handleProcessHighestPriority(scheduler);
                break;
            case 3:
                handleSearchById(scheduler);
                break;
            case 4:
                handleListSortedByDeadline(scheduler);
                break;
            case 5:
                handleFilterByStatus(scheduler);
                break;
            case 0:
                std::cout << "Exiting Task Scheduler. Goodbye!\n";
                return;
            default:
                std::cout << "  Invalid menu option. Please choose 0 through 5.\n";
                break;
        }
    }
}

} // namespace

int main() {
    TaskScheduler scheduler;
    runAutomatedDemo(scheduler);
    runInteractiveMenu(scheduler);
    return 0;
}
