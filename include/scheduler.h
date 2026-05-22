/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  scheduler.h — Base scheduler class and all algorithm declarations
 * ============================================================================
 */

#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "process.h"
#include <vector>
#include <string>
#include <queue>
#include <deque>
#include <algorithm>
#include <climits>
#include <memory>

/* ── Abstract Base Scheduler ──────────────────────────────────────────────── */
class Scheduler {
public:
    virtual ~Scheduler() = default;

    /**
     * Run the scheduling algorithm on the given processes.
     * Populates each process's metrics (wait_time, turnaround_time, etc.)
     * and returns a timeline of execution events for Gantt chart rendering.
     */
    virtual std::vector<ExecutionEvent> schedule(std::vector<Process>& processes) = 0;

    /** Human-readable name of the scheduling algorithm. */
    virtual std::string getName() const = 0;
};

/* ── FCFS — First Come First Serve ────────────────────────────────────────── */
class FCFSScheduler : public Scheduler {
public:
    std::vector<ExecutionEvent> schedule(std::vector<Process>& processes) override;
    std::string getName() const override { return "First Come First Serve (FCFS)"; }
};

/* ── SJF — Shortest Job First (Non-Preemptive) ───────────────────────────── */
class SJFScheduler : public Scheduler {
public:
    std::vector<ExecutionEvent> schedule(std::vector<Process>& processes) override;
    std::string getName() const override { return "Shortest Job First (SJF)"; }
};

/* ── SRTF — Shortest Remaining Time First (Preemptive SJF) ───────────────── */
class SRTFScheduler : public Scheduler {
public:
    std::vector<ExecutionEvent> schedule(std::vector<Process>& processes) override;
    std::string getName() const override { return "Shortest Remaining Time First (SRTF)"; }
};

/* ── Round Robin ──────────────────────────────────────────────────────────── */
class RoundRobinScheduler : public Scheduler {
    int quantum;
public:
    explicit RoundRobinScheduler(int q = 4);
    std::vector<ExecutionEvent> schedule(std::vector<Process>& processes) override;
    std::string getName() const override;
    int getQuantum() const { return quantum; }
};

/* ── Priority Scheduling (Preemptive & Non-Preemptive) ────────────────────── */
class PriorityScheduler : public Scheduler {
    bool preemptive;
public:
    explicit PriorityScheduler(bool preemptive = false);
    std::vector<ExecutionEvent> schedule(std::vector<Process>& processes) override;
    std::string getName() const override;
};

/* ── MLFQ — Multilevel Feedback Queue ─────────────────────────────────────── */
class MLFQScheduler : public Scheduler {
    std::vector<int> quanta;    // Time quantum for each queue level
    int aging_threshold;         // Time units before aging promotes a process
public:
    explicit MLFQScheduler(std::vector<int> quanta = {4, 8, 16}, int aging = 15);
    std::vector<ExecutionEvent> schedule(std::vector<Process>& processes) override;
    std::string getName() const override { return "Multilevel Feedback Queue (MLFQ)"; }
};

/* ── Factory Helper ───────────────────────────────────────────────────────── */
std::unique_ptr<Scheduler> createScheduler(int choice, int quantum = 4);

#endif // SCHEDULER_H
