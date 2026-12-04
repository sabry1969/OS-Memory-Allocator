# OS Memory Allocator Simulator

A C++17 console-based simulator that models and compares dynamic memory allocation strategies in Operating Systems: **First-Fit**, **Best-Fit**, and **Worst-Fit**, complete with deallocation, fragmentation metrics, and ASCII visualizations.

---

## Features

- **Runtime Algorithm Selection & Switching:** Choose or switch between First-Fit, Best-Fit, and Worst-Fit dynamically at runtime.
- **Dynamic Partition Configuration:** Enter custom memory partition sizes at startup or reconfigure them at any time.
- **Deallocation Support:** Free allocated processes and reuse memory partitions to simulate real-world workloads.
- **Console Visualization:** Formatted partition table and proportional ASCII bar chart showing used space (`#`), internal fragmentation (`~`), and free space (`.`).
- **Metrics & 3-Algorithm Comparison:** Computes total/used/free memory, utilization %, internal fragmentation, and external fragmentation, and automatically determines the most efficient algorithm for a given workload.
- **Input Validation & Unit Tests:** Safe input handling via `InputValidator` and automated unit tests using `cassert`.

---

## Project Structure

```text
OS-Memory-Allocator/
├── CMakeLists.txt
├── README.md
├── include/
│   ├── MemoryBlock.h      # Core data models (MemoryBlock, AllocationStrategy, ProcessRequest)
│   ├── Allocator.h        # First-Fit, Best-Fit, Worst-Fit, and Deallocation
│   ├── Metrics.h          # Utilization, fragmentation, and 3-algorithm comparison
│   ├── Visualizer.h       # Console table, ASCII bar chart, and report printer
│   └── InputValidator.h   # Safe runtime input validation
├── src/
│   ├── Allocator.cpp
│   ├── Metrics.cpp
│   ├── Visualizer.cpp
│   └── main.cpp           # Interactive CLI menu
├── tests/
│   └── test_main.cpp      # Unit tests for allocation, deallocation, and comparison
└── screenshots/           # Terminal output screenshots
```

---

## How the Algorithms Work

| Algorithm | Strategy | Pros | Cons |
| :--- | :--- | :--- | :--- |
| **First-Fit** | Allocates the **first** free partition large enough. | Fast search time. | May leave small unusable fragments near the beginning. |
| **Best-Fit** | Allocates the **smallest** free partition large enough. | Minimizes internal fragmentation. | Slower search; tends to create tiny leftover partitions. |
| **Worst-Fit** | Allocates the **largest** free partition available. | Leaves larger leftover partitions. | Consumes large partitions early; slower search. |

---

## Build & Run

### Option 1: Using `g++` (C++17)

**Build and run the simulator:**
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o memory_allocator
./memory_allocator
```

**Build and run the unit tests:**
```bash
g++ -std=c++17 -Wall -Wextra -Iinclude src/Allocator.cpp src/Metrics.cpp tests/test_main.cpp -o run_tests
./run_tests
```

### Option 2: Using `CMake`
```bash
cmake -B build
cmake --build build
./build/memory_allocator
ctest --test-dir build --output-on-failure
```

---

## Sample Comparison Result

For partitions `[600, 300, 200, 500, 100]` and processes `P1(212), P2(417), P3(112), P4(426)`:
- **Best-Fit** successfully allocates all 4 processes (`P1 -> 300`, `P2 -> 500`, `P3 -> 200`, `P4 -> 600`), achieving the highest utilization and **0 failed allocations**.

---

## Screenshots

### Memory Table & ASCII Bar Chart
![Memory Table and Bar Chart](screenshots/table_and_chart.png)

### 3-Algorithm Comparison Report
![Algorithm Comparison](screenshots/comparison.png)