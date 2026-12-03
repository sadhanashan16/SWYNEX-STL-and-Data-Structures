# SWYNEX-STL-and-Data-Structures

**Internship Task 2: STL and Data Structures** — A practical console **Task Scheduler & Priority Queue Manager** built in modern C++17 using the Standard Template Library (STL).

## Project Overview

This application models a real-world task scheduler that manages tasks with titles, numeric priority levels (`1` = lowest to `10` = highest), ISO deadlines (`YYYY-MM-DD`), and lifecycle status (`Pending` / `Completed`).

On startup, `main.cpp` runs an **automated demonstration** highlighting every STL container and algorithm in action, and then transitions into an **interactive console menu**:

1. **Add Task** — Validates title, priority (`1–10`), and deadline (`YYYY-MM-DD`), assigns a unique ID, and inserts into the scheduler.
2. **Process Highest-Priority Task** — Extracts and completes the highest-priority pending task in `O(log n)` time.
3. **Search Task by ID** — Looks up any task by its unique ID in `O(1)` average time.
4. **List Tasks Sorted by Deadline** — Displays all tasks sorted chronologically by deadline along with a task summary.
5. **Filter Completed/Pending Tasks** — Filters and displays either `Pending` or `Completed` tasks.
0. **Exit** — Cleanly terminates the program.

## File Structure

```text
SWYNEX-STL-and-Data-Structures/
├── Task.h              # Task struct, TaskStatus enum, and custom TaskPriorityComparator
├── TaskScheduler.h     # TaskScheduler class interface and TaskSummary struct
├── TaskScheduler.cpp   # STL container & algorithm implementations and input validation
├── main.cpp            # Automated STL showcase followed by the interactive console menu
├── .gitignore          # Ignores compiled binaries and object files (*.exe, *.out, *.o, *.obj)
└── README.md           # Project documentation, STL complexity analysis, and build instructions
```

## STL Containers & Algorithms Used

| Component | STL Feature | Why It Was Chosen | Time Complexity |
| :--- | :--- | :--- | :--- |
| **Priority Scheduling** | `std::priority_queue` + `TaskPriorityComparator` | Maintains a binary max-heap over `std::vector<Task>` so the most urgent pending task (highest priority, breaking ties by earliest deadline then lowest ID) is always at the top. Paired with lazy deletion against `std::unordered_map` so completed tasks are skipped cleanly. | `push`: `O(log n)`<br>`top`: `O(1)`<br>`pop`: `O(log n)` |
| **Fast Lookup & Updates** | `std::unordered_map<int, Task>` | Hash-table mapping from unique task ID to `Task` record serves as the single source of truth for instant lookups (`findTaskById`) and status updates (`updateTaskStatus`, `processHighestPriorityTask`). | Lookup / Insert / Update: `O(1)` average, `O(n)` worst-case |
| **Dynamic Materialization** | `std::vector<Task>` | Provides contiguous, cache-friendly random-access storage required by `<algorithm>` functions when exporting, sorting, filtering, and summarizing tasks. | `push_back`: `O(1)` amortized |
| **Deadline Sorting** | `std::sort` (`<algorithm>`) | Sorts tasks chronologically by `YYYY-MM-DD` deadline (breaking ties by higher priority, then lower ID) in `getTasksSortedByDeadline()`. | `O(n log n)` |
| **Filtering & Search** | `std::find_if` (`<algorithm>`) | Scans `std::vector<Task>` with predicates to filter tasks by status (`filterTasksByStatus`) and locate the first task matching a title keyword (`findFirstTaskByKeyword`). | `O(n)` |
| **Summary Metrics** | `std::count_if` (`<algorithm>`) | Counts `Pending`, `Completed`, and high-priority pending (`priority >= 8`) tasks in `getSummary()` without manual loop bookkeeping. | `O(n)` |

## Compile & Run Instructions

Compile all `.cpp` files with C++17 and strict warning flags:

### Windows (PowerShell / Command Prompt with MinGW `g++`)

```powershell
g++ -std=c++17 -Wall -Wextra -Werror main.cpp TaskScheduler.cpp -o task_scheduler.exe
.\task_scheduler.exe
```

### Linux (`g++`)

```bash
g++ -std=c++17 -Wall -Wextra -Werror main.cpp TaskScheduler.cpp -o task_scheduler.out
./task_scheduler.out
```

### macOS (`g++` / Apple Clang via `g++`)

```bash
g++ -std=c++17 -Wall -Wextra -Werror main.cpp TaskScheduler.cpp -o task_scheduler.out
./task_scheduler.out
```
