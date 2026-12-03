#ifndef TASK_SCHEDULER_H
#define TASK_SCHEDULER_H

#include "Task.h"

#include <cstddef>
#include <queue>
#include <string>
#include <unordered_map>
#include <vector>

/**
 * @brief Aggregated counts computed via std::count_if.
 */
struct TaskSummary {
    std::size_t total;
    std::size_t pending;
    std::size_t completed;
    std::size_t highPriorityPending;
};

/**
 * @brief Manages tasks using STL containers and algorithms:
 *  - std::priority_queue for O(log n) highest-priority scheduling
 *  - std::unordered_map for O(1) average-time lookup and status updates by ID
 *  - std::vector with <algorithm> (std::sort, std::find_if, std::count_if)
 */
class TaskScheduler {
public:
    TaskScheduler();

    /**
     * @brief Adds a new pending task and returns its assigned positive ID, or -1 if invalid.
     */
    int addTask(const std::string& title, int priority, const std::string& deadline);

    /**
     * @brief Pops and completes the highest-priority pending task in O(log n) amortized time.
     * @return true if a pending task was processed; false if the pending queue is empty.
     */
    bool processHighestPriorityTask(Task& processedTask);

    /**
     * @brief Inspects the highest-priority pending task without removing or completing it.
     */
    bool peekHighestPriorityTask(Task& topTask);

    /**
     * @brief Looks up a task by ID in O(1) average time using std::unordered_map.
     */
    bool findTaskById(int id, Task& outTask) const;

    /**
     * @brief Updates a task's status in O(1) average time using std::unordered_map.
     */
    bool updateTaskStatus(int id, TaskStatus newStatus);

    /**
     * @brief Returns all tasks in a std::vector sorted by task ID.
     */
    std::vector<Task> getAllTasks() const;

    /**
     * @brief Returns all tasks sorted chronologically by deadline using std::sort.
     */
    std::vector<Task> getTasksSortedByDeadline() const;

    /**
     * @brief Filters tasks by status using std::find_if over a std::vector.
     */
    std::vector<Task> filterTasksByStatus(TaskStatus status) const;

    /**
     * @brief Finds the first task whose title contains keyword (case-insensitive) via std::find_if.
     */
    bool findFirstTaskByKeyword(const std::string& keyword, Task& outTask) const;

    /**
     * @brief Summarizes task counts using std::count_if over a std::vector.
     */
    TaskSummary getSummary() const;

    /**
     * @brief Validates priority is within [1, 10].
     */
    static bool isValidPriority(int priority);

    /**
     * @brief Validates YYYY-MM-DD calendar date format.
     */
    static bool isValidDeadline(const std::string& deadline);

private:
    std::unordered_map<int, Task> taskMap_;
    std::priority_queue<Task, std::vector<Task>, TaskPriorityComparator> priorityQueue_;
    int nextId_;

    void pruneCompletedTop();
};

#endif // TASK_SCHEDULER_H
