#ifndef TASK_H
#define TASK_H

#include <string>

/**
 * @brief Lifecycle state of a scheduled task.
 */
enum class TaskStatus {
    Pending,
    Completed
};

/**
 * @brief Converts a TaskStatus enum value into a human-readable label.
 */
inline std::string taskStatusToString(TaskStatus status) {
    return (status == TaskStatus::Completed) ? "Completed" : "Pending";
}

/**
 * @brief Represents a single unit of work managed by the TaskScheduler.
 */
struct Task {
    int id;
    std::string title;
    int priority;          // 1 (Lowest) to 10 (Highest)
    std::string deadline;  // ISO format YYYY-MM-DD for lexicographical chronological sorting
    TaskStatus status;

    Task()
        : id(0), title(""), priority(1), deadline("9999-12-31"), status(TaskStatus::Pending) {}

    Task(int taskId,
         const std::string& taskTitle,
         int taskPriority,
         const std::string& taskDeadline,
         TaskStatus taskStatus = TaskStatus::Pending)
        : id(taskId),
          title(taskTitle),
          priority(taskPriority),
          deadline(taskDeadline),
          status(taskStatus) {}
};

/**
 * @brief Custom max-heap comparator for std::priority_queue.
 *
 * std::priority_queue places the element considered "greatest" at the top, so
 * returning true means `lhs` has LOWER scheduling priority than `rhs`:
 *   1. Higher numeric priority comes first.
 *   2. For equal priority, earlier deadline (lexicographically smaller YYYY-MM-DD) comes first.
 *   3. For equal priority and deadline, smaller task ID comes first (FIFO tie-breaker).
 */
struct TaskPriorityComparator {
    bool operator()(const Task& lhs, const Task& rhs) const {
        if (lhs.priority != rhs.priority) {
            return lhs.priority < rhs.priority;
        }
        if (lhs.deadline != rhs.deadline) {
            return lhs.deadline > rhs.deadline;
        }
        return lhs.id > rhs.id;
    }
};

#endif // TASK_H
