# OS Process Scheduling Simulator

A cross-platform interactive CPU scheduling simulator built in C++17. Supports 6 major scheduling algorithms with colored Gantt chart visualization, per-process metrics, and side-by-side algorithm comparison.

## Features

- **6 Scheduling Algorithms**: FCFS, SJF, SRTF, Round Robin, Priority (Preemptive & Non-Preemptive), MLFQ
- **Interactive Terminal UI**: Colored menus, ASCII art banner, box-drawing characters
- **Gantt Chart Visualization**: Color-coded ASCII Gantt charts with time labels
- **Performance Metrics**: Average wait time, turnaround time, response time, CPU utilization, throughput
- **Algorithm Comparison**: Run all algorithms on the same process set and compare results
- **Random Process Generation**: Generate test processes with configurable parameters
- **Cross-Platform**: Works on macOS and Linux (ANSI terminal support)

## Requirements

- **Compiler**: g++ with C++17 support (GCC 7+ or Clang 5+)
- **OS**: macOS or Linux
- **Terminal**: Any terminal with ANSI escape code support

## Build & Run

```bash
# Build
make

# Build and run
make run

# Clean build artifacts
make clean
```

## Quick Start

1. Run `./scheduler_sim`
2. Select **"Generate Random Processes"** (option 2) to create a test set
3. Select **"Compare All Algorithms"** (option 5) to see all algorithms side-by-side
4. Or select **"Select & Run Algorithm"** (option 4) to run a specific algorithm

## Algorithms

| Algorithm | Type | Description |
|-----------|------|-------------|
| FCFS | Non-preemptive | Processes served in arrival order |
| SJF | Non-preemptive | Shortest burst time selected first |
| SRTF | Preemptive | Shortest remaining time preempts current |
| Round Robin | Preemptive | Fixed time quantum, circular queue |
| Priority | Both | Lower number = higher priority |
| MLFQ | Preemptive | 3-level feedback queue with aging |

## Project Structure

```
├── Makefile              # Build system
├── README.md             # This file
├── include/              # Header files
│   ├── process.h         # Process data structure
│   ├── scheduler.h       # Scheduler base + algorithm classes
│   ├── gantt_chart.h     # Gantt chart renderer
│   ├── metrics.h         # Performance metrics
│   ├── ui.h              # Terminal UI
│   └── utils.h           # Utilities
├── src/                  # Source files
│   ├── main.cpp          # Entry point
│   ├── process.cpp       # Process implementation
│   ├── scheduler.cpp     # Algorithm implementations
│   ├── gantt_chart.cpp   # Gantt chart rendering
│   ├── metrics.cpp       # Metrics computation
│   ├── ui.cpp            # UI implementation
│   └── utils.cpp         # Utility functions
└── docs/                 # Documentation
    └── proposal.md       # Project proposal
```
