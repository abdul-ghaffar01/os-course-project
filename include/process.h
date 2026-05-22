/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  process.h — Process data structure and execution event definitions
 * ============================================================================
 */

#ifndef PROCESS_H
#define PROCESS_H

#include <string>
#include <vector>
#include <iostream>

/* ── Process State Enum ───────────────────────────────────────────────────── */
enum class ProcessState {
    NEW,
    READY,
    RUNNING,
    WAITING,
    TERMINATED
};

/* ── Process Structure ────────────────────────────────────────────────────── */
struct Process {
    int pid;                 // Unique process identifier
    std::string name;        // Display name (e.g., "P1")
    int arrival_time;        // Time at which process arrives in ready queue
    int burst_time;          // Total CPU burst time required
    int remaining_time;      // Remaining burst time (for preemptive algorithms)
    int priority;            // Priority level (lower number = higher priority)

    /* ── Scheduling Metrics ─────────────────────────────────────────────── */
    int start_time;          // First time this process was scheduled (-1 if not yet)
    int completion_time;     // Time at which process finishes execution
    int wait_time;           // Total time spent waiting in ready queue
    int turnaround_time;     // Completion time - Arrival time
    int response_time;       // First scheduled time - Arrival time

    /* ── MLFQ-Specific ──────────────────────────────────────────────────── */
    int queue_level;         // Current queue level in MLFQ (0 = highest priority)

    ProcessState state;      // Current process state

    /* ── Constructors ───────────────────────────────────────────────────── */
    Process();
    Process(int pid, int arrival, int burst, int priority = 0);

    /* ── Methods ────────────────────────────────────────────────────────── */
    void reset();                           // Reset metrics for re-simulation
    std::string stateToString() const;      // Convert state enum to string
};

/* ── Execution Event (for Gantt chart timeline) ───────────────────────────── */
struct ExecutionEvent {
    int pid;          // Process ID (-1 indicates CPU idle)
    int start_time;   // Start of this execution slice
    int end_time;     // End of this execution slice

    ExecutionEvent(int pid, int start, int end);
};

#endif // PROCESS_H
