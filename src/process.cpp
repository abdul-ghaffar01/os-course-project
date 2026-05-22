/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  process.cpp — Process and ExecutionEvent implementation
 * ============================================================================
 */

#include "process.h"

/* ── Default Constructor ──────────────────────────────────────────────────── */
Process::Process()
    : pid(0), name(""), arrival_time(0), burst_time(0),
      remaining_time(0), priority(0), start_time(-1),
      completion_time(0), wait_time(0), turnaround_time(0),
      response_time(-1), queue_level(0), state(ProcessState::NEW) {}

/* ── Parameterized Constructor ────────────────────────────────────────────── */
Process::Process(int pid, int arrival, int burst, int priority)
    : pid(pid), arrival_time(arrival), burst_time(burst),
      remaining_time(burst), priority(priority), start_time(-1),
      completion_time(0), wait_time(0), turnaround_time(0),
      response_time(-1), queue_level(0), state(ProcessState::NEW)
{
    name = "P" + std::to_string(pid);
}

/* ── Reset all scheduling metrics for re-simulation ───────────────────────── */
void Process::reset() {
    remaining_time  = burst_time;
    start_time      = -1;
    completion_time = 0;
    wait_time       = 0;
    turnaround_time = 0;
    response_time   = -1;
    queue_level     = 0;
    state           = ProcessState::NEW;
}

/* ── Convert state enum to human-readable string ──────────────────────────── */
std::string Process::stateToString() const {
    switch (state) {
        case ProcessState::NEW:        return "NEW";
        case ProcessState::READY:      return "READY";
        case ProcessState::RUNNING:    return "RUNNING";
        case ProcessState::WAITING:    return "WAITING";
        case ProcessState::TERMINATED: return "TERMINATED";
        default:                       return "UNKNOWN";
    }
}

/* ── ExecutionEvent Constructor ────────────────────────────────────────────── */
ExecutionEvent::ExecutionEvent(int pid, int start, int end)
    : pid(pid), start_time(start), end_time(end) {}
