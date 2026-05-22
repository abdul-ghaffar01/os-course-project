/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  scheduler.cpp — Implementation of all scheduling algorithms
 *
 *  Algorithms implemented:
 *    1. FCFS  — First Come First Serve
 *    2. SJF   — Shortest Job First (Non-Preemptive)
 *    3. SRTF  — Shortest Remaining Time First (Preemptive)
 *    4. RR    — Round Robin
 *    5. PS    — Priority Scheduling (Preemptive & Non-Preemptive)
 *    6. MLFQ  — Multilevel Feedback Queue
 * ============================================================================
 */

#include "scheduler.h"
#include <algorithm>
#include <queue>
#include <deque>
#include <climits>
#include <sstream>

/* =========================================================================
 *  1. FCFS — First Come First Serve
 *
 *  Logic: Processes are served in order of arrival. The CPU executes each
 *  process to completion before moving to the next. If the CPU becomes idle
 *  (no process has arrived yet), it waits until the next arrival.
 * ========================================================================= */
std::vector<ExecutionEvent> FCFSScheduler::schedule(std::vector<Process>& processes) {
    std::vector<ExecutionEvent> timeline;

    // Sort by arrival time; break ties by PID
    std::sort(processes.begin(), processes.end(),
        [](const Process& a, const Process& b) {
            return a.arrival_time < b.arrival_time ||
                   (a.arrival_time == b.arrival_time && a.pid < b.pid);
        });

    int current_time = 0;

    for (auto& p : processes) {
        p.reset();

        // If CPU is idle, insert an idle event and advance time
        if (current_time < p.arrival_time) {
            timeline.emplace_back(-1, current_time, p.arrival_time);
            current_time = p.arrival_time;
        }

        // Schedule this process
        p.start_time     = current_time;
        p.response_time  = current_time - p.arrival_time;
        p.state          = ProcessState::RUNNING;

        timeline.emplace_back(p.pid, current_time, current_time + p.burst_time);

        current_time       += p.burst_time;
        p.completion_time   = current_time;
        p.turnaround_time   = p.completion_time - p.arrival_time;
        p.wait_time         = p.turnaround_time - p.burst_time;
        p.remaining_time    = 0;
        p.state             = ProcessState::TERMINATED;
    }

    return timeline;
}


/* =========================================================================
 *  2. SJF — Shortest Job First (Non-Preemptive)
 *
 *  Logic: At each decision point (when the CPU becomes free), select the
 *  arrived process with the shortest burst time. Once a process starts,
 *  it runs to completion without interruption.
 * ========================================================================= */
std::vector<ExecutionEvent> SJFScheduler::schedule(std::vector<Process>& processes) {
    std::vector<ExecutionEvent> timeline;

    for (auto& p : processes) p.reset();

    int n = static_cast<int>(processes.size());
    int completed = 0;
    int current_time = 0;
    std::vector<bool> done(n, false);

    while (completed < n) {
        // Find the arrived process with shortest burst time
        int idx = -1;
        int min_burst = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (!done[i] && processes[i].arrival_time <= current_time) {
                if (processes[i].burst_time < min_burst ||
                    (processes[i].burst_time == min_burst && idx >= 0 &&
                     processes[i].arrival_time < processes[idx].arrival_time)) {
                    min_burst = processes[i].burst_time;
                    idx = i;
                }
            }
        }

        // No process available — advance to next arrival
        if (idx == -1) {
            int next_arrival = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (!done[i])
                    next_arrival = std::min(next_arrival, processes[i].arrival_time);
            }
            timeline.emplace_back(-1, current_time, next_arrival);
            current_time = next_arrival;
            continue;
        }

        Process& p       = processes[idx];
        p.start_time     = current_time;
        p.response_time  = current_time - p.arrival_time;

        timeline.emplace_back(p.pid, current_time, current_time + p.burst_time);

        current_time       += p.burst_time;
        p.completion_time   = current_time;
        p.turnaround_time   = p.completion_time - p.arrival_time;
        p.wait_time         = p.turnaround_time - p.burst_time;
        p.remaining_time    = 0;
        p.state             = ProcessState::TERMINATED;
        done[idx]           = true;
        completed++;
    }

    return timeline;
}


/* =========================================================================
 *  3. SRTF — Shortest Remaining Time First (Preemptive SJF)
 *
 *  Logic: At every time unit, pick the process with the shortest remaining
 *  burst time. If a newly arrived process has a shorter remaining time than
 *  the current one, it preempts immediately. Adjacent events for the same
 *  process are merged to produce a clean Gantt chart.
 * ========================================================================= */
std::vector<ExecutionEvent> SRTFScheduler::schedule(std::vector<Process>& processes) {
    std::vector<ExecutionEvent> timeline;

    for (auto& p : processes) p.reset();

    int n = static_cast<int>(processes.size());
    int completed = 0;
    int current_time = 0;

    while (completed < n) {
        // Find arrived process with shortest remaining time
        int idx = -1;
        int min_remaining = INT_MAX;

        for (int i = 0; i < n; i++) {
            if (processes[i].remaining_time > 0 &&
                processes[i].arrival_time <= current_time) {
                if (processes[i].remaining_time < min_remaining ||
                    (processes[i].remaining_time == min_remaining && idx >= 0 &&
                     processes[i].arrival_time < processes[idx].arrival_time)) {
                    min_remaining = processes[i].remaining_time;
                    idx = i;
                }
            }
        }

        // No process ready — advance to next arrival
        if (idx == -1) {
            int next_arrival = INT_MAX;
            for (int i = 0; i < n; i++) {
                if (processes[i].remaining_time > 0)
                    next_arrival = std::min(next_arrival, processes[i].arrival_time);
            }
            if (next_arrival == INT_MAX) break;

            if (!timeline.empty() && timeline.back().pid == -1) {
                timeline.back().end_time = next_arrival;
            } else {
                timeline.emplace_back(-1, current_time, next_arrival);
            }
            current_time = next_arrival;
            continue;
        }

        Process& p = processes[idx];
        if (p.start_time == -1) {
            p.start_time    = current_time;
            p.response_time = current_time - p.arrival_time;
        }

        // Merge adjacent events for the same process
        if (!timeline.empty() && timeline.back().pid == p.pid) {
            timeline.back().end_time = current_time + 1;
        } else {
            timeline.emplace_back(p.pid, current_time, current_time + 1);
        }

        p.remaining_time--;
        current_time++;

        if (p.remaining_time == 0) {
            p.completion_time   = current_time;
            p.turnaround_time   = p.completion_time - p.arrival_time;
            p.wait_time         = p.turnaround_time - p.burst_time;
            p.state             = ProcessState::TERMINATED;
            completed++;
        }
    }

    return timeline;
}


/* =========================================================================
 *  4. Round Robin
 *
 *  Logic: Maintain a circular ready queue. Each process gets at most
 *  `quantum` time units per turn. If it doesn't finish, it goes to
 *  the back of the queue. Newly arrived processes are added to the queue
 *  before the current process is re-added (to ensure fairness).
 * ========================================================================= */
RoundRobinScheduler::RoundRobinScheduler(int q) : quantum(q) {}

std::string RoundRobinScheduler::getName() const {
    return "Round Robin (RR, q=" + std::to_string(quantum) + ")";
}

std::vector<ExecutionEvent> RoundRobinScheduler::schedule(std::vector<Process>& processes) {
    std::vector<ExecutionEvent> timeline;

    for (auto& p : processes) p.reset();

    int n = static_cast<int>(processes.size());
    int completed = 0;
    int current_time = 0;

    // Sort indices by arrival time
    std::vector<int> indices(n);
    for (int i = 0; i < n; i++) indices[i] = i;
    std::sort(indices.begin(), indices.end(), [&](int a, int b) {
        return processes[a].arrival_time < processes[b].arrival_time ||
               (processes[a].arrival_time == processes[b].arrival_time &&
                processes[a].pid < processes[b].pid);
    });

    std::deque<int> ready_queue;
    std::vector<bool> in_queue(n, false);
    int next_idx = 0;

    // Enqueue initially arrived processes
    while (next_idx < n &&
           processes[indices[next_idx]].arrival_time <= current_time) {
        ready_queue.push_back(indices[next_idx]);
        in_queue[indices[next_idx]] = true;
        next_idx++;
    }

    while (completed < n) {
        if (ready_queue.empty()) {
            // CPU idle — advance to next arrival
            if (next_idx < n) {
                int next_arrival = processes[indices[next_idx]].arrival_time;
                timeline.emplace_back(-1, current_time, next_arrival);
                current_time = next_arrival;

                while (next_idx < n &&
                       processes[indices[next_idx]].arrival_time <= current_time) {
                    ready_queue.push_back(indices[next_idx]);
                    in_queue[indices[next_idx]] = true;
                    next_idx++;
                }
            } else {
                break;
            }
            continue;
        }

        int idx = ready_queue.front();
        ready_queue.pop_front();
        Process& p = processes[idx];

        if (p.start_time == -1) {
            p.start_time    = current_time;
            p.response_time = current_time - p.arrival_time;
        }

        int exec_time = std::min(quantum, p.remaining_time);
        timeline.emplace_back(p.pid, current_time, current_time + exec_time);

        current_time       += exec_time;
        p.remaining_time   -= exec_time;

        // Enqueue newly arrived processes BEFORE re-adding current process
        while (next_idx < n &&
               processes[indices[next_idx]].arrival_time <= current_time) {
            ready_queue.push_back(indices[next_idx]);
            in_queue[indices[next_idx]] = true;
            next_idx++;
        }

        if (p.remaining_time == 0) {
            p.completion_time   = current_time;
            p.turnaround_time   = p.completion_time - p.arrival_time;
            p.wait_time         = p.turnaround_time - p.burst_time;
            p.state             = ProcessState::TERMINATED;
            completed++;
        } else {
            ready_queue.push_back(idx);  // Re-add to back of queue
        }
    }

    return timeline;
}


/* =========================================================================
 *  5. Priority Scheduling (Preemptive & Non-Preemptive)
 *
 *  Logic: Lower priority number = higher priority.
 *  - Non-preemptive: like SJF but selects by priority instead of burst.
 *  - Preemptive: at each time unit, if a higher-priority process has
 *    arrived, it preempts the current process.
 * ========================================================================= */
PriorityScheduler::PriorityScheduler(bool preemptive) : preemptive(preemptive) {}

std::string PriorityScheduler::getName() const {
    return preemptive
        ? "Priority Scheduling (Preemptive)"
        : "Priority Scheduling (Non-Preemptive)";
}

std::vector<ExecutionEvent> PriorityScheduler::schedule(std::vector<Process>& processes) {
    std::vector<ExecutionEvent> timeline;

    for (auto& p : processes) p.reset();

    int n = static_cast<int>(processes.size());
    int completed = 0;
    int current_time = 0;

    if (!preemptive) {
        /* ── Non-Preemptive Priority ──────────────────────────────────────── */
        std::vector<bool> done(n, false);

        while (completed < n) {
            int idx = -1;
            int best_priority = INT_MAX;

            for (int i = 0; i < n; i++) {
                if (!done[i] && processes[i].arrival_time <= current_time) {
                    if (processes[i].priority < best_priority ||
                        (processes[i].priority == best_priority && idx >= 0 &&
                         processes[i].arrival_time < processes[idx].arrival_time)) {
                        best_priority = processes[i].priority;
                        idx = i;
                    }
                }
            }

            if (idx == -1) {
                int next_arrival = INT_MAX;
                for (int i = 0; i < n; i++) {
                    if (!done[i])
                        next_arrival = std::min(next_arrival,
                                                processes[i].arrival_time);
                }
                timeline.emplace_back(-1, current_time, next_arrival);
                current_time = next_arrival;
                continue;
            }

            Process& p       = processes[idx];
            p.start_time     = current_time;
            p.response_time  = current_time - p.arrival_time;

            timeline.emplace_back(p.pid, current_time,
                                  current_time + p.burst_time);

            current_time       += p.burst_time;
            p.completion_time   = current_time;
            p.turnaround_time   = p.completion_time - p.arrival_time;
            p.wait_time         = p.turnaround_time - p.burst_time;
            p.remaining_time    = 0;
            p.state             = ProcessState::TERMINATED;
            done[idx]           = true;
            completed++;
        }

    } else {
        /* ── Preemptive Priority ──────────────────────────────────────────── */
        while (completed < n) {
            int idx = -1;
            int best_priority = INT_MAX;

            for (int i = 0; i < n; i++) {
                if (processes[i].remaining_time > 0 &&
                    processes[i].arrival_time <= current_time) {
                    if (processes[i].priority < best_priority ||
                        (processes[i].priority == best_priority && idx >= 0 &&
                         processes[i].arrival_time < processes[idx].arrival_time)) {
                        best_priority = processes[i].priority;
                        idx = i;
                    }
                }
            }

            if (idx == -1) {
                int next_arrival = INT_MAX;
                for (int i = 0; i < n; i++) {
                    if (processes[i].remaining_time > 0)
                        next_arrival = std::min(next_arrival,
                                                processes[i].arrival_time);
                }
                if (next_arrival == INT_MAX) break;

                if (!timeline.empty() && timeline.back().pid == -1) {
                    timeline.back().end_time = next_arrival;
                } else {
                    timeline.emplace_back(-1, current_time, next_arrival);
                }
                current_time = next_arrival;
                continue;
            }

            Process& p = processes[idx];
            if (p.start_time == -1) {
                p.start_time    = current_time;
                p.response_time = current_time - p.arrival_time;
            }

            // Merge adjacent events for same process
            if (!timeline.empty() && timeline.back().pid == p.pid) {
                timeline.back().end_time = current_time + 1;
            } else {
                timeline.emplace_back(p.pid, current_time, current_time + 1);
            }

            p.remaining_time--;
            current_time++;

            if (p.remaining_time == 0) {
                p.completion_time   = current_time;
                p.turnaround_time   = p.completion_time - p.arrival_time;
                p.wait_time         = p.turnaround_time - p.burst_time;
                p.state             = ProcessState::TERMINATED;
                completed++;
            }
        }
    }

    return timeline;
}


/* =========================================================================
 *  6. MLFQ — Multilevel Feedback Queue
 *
 *  Logic: Multiple priority queues with increasing time quanta.
 *  - New processes enter the highest-priority queue (Q0).
 *  - If a process uses its full quantum without finishing, it is demoted
 *    to the next lower queue.
 *  - The lowest queue uses FCFS (runs to completion).
 *  - Aging: processes waiting too long in a lower queue are promoted
 *    to prevent starvation.
 * ========================================================================= */
MLFQScheduler::MLFQScheduler(std::vector<int> quanta, int aging)
    : quanta(std::move(quanta)), aging_threshold(aging) {}

std::vector<ExecutionEvent> MLFQScheduler::schedule(std::vector<Process>& processes) {
    std::vector<ExecutionEvent> timeline;

    for (auto& p : processes) {
        p.reset();
        p.queue_level = 0;
    }

    int n = static_cast<int>(processes.size());
    int num_queues = static_cast<int>(quanta.size());
    int completed = 0;
    int current_time = 0;

    // Sort process indices by arrival time
    std::vector<int> sorted_indices(n);
    for (int i = 0; i < n; i++) sorted_indices[i] = i;
    std::sort(sorted_indices.begin(), sorted_indices.end(),
        [&](int a, int b) {
            return processes[a].arrival_time < processes[b].arrival_time ||
                   (processes[a].arrival_time == processes[b].arrival_time &&
                    processes[a].pid < processes[b].pid);
        });

    // One deque per queue level
    std::vector<std::deque<int>> queues(num_queues);
    std::vector<int> wait_counter(n, 0);  // tracks wait time for aging
    int next_idx = 0;

    // Enqueue initially arrived processes into Q0
    while (next_idx < n &&
           processes[sorted_indices[next_idx]].arrival_time <= current_time) {
        int pi = sorted_indices[next_idx];
        queues[0].push_back(pi);
        processes[pi].queue_level = 0;
        next_idx++;
    }

    while (completed < n) {
        // Find highest-priority non-empty queue
        int active_queue = -1;
        for (int q = 0; q < num_queues; q++) {
            if (!queues[q].empty()) {
                active_queue = q;
                break;
            }
        }

        if (active_queue == -1) {
            // All queues empty — advance to next arrival
            if (next_idx < n) {
                int next_arrival =
                    processes[sorted_indices[next_idx]].arrival_time;
                timeline.emplace_back(-1, current_time, next_arrival);
                current_time = next_arrival;

                while (next_idx < n &&
                       processes[sorted_indices[next_idx]].arrival_time
                           <= current_time) {
                    int pi = sorted_indices[next_idx];
                    queues[0].push_back(pi);
                    processes[pi].queue_level = 0;
                    next_idx++;
                }
            } else {
                break;
            }
            continue;
        }

        // Dequeue from the active queue
        int idx = queues[active_queue].front();
        queues[active_queue].pop_front();
        Process& p = processes[idx];

        if (p.start_time == -1) {
            p.start_time    = current_time;
            p.response_time = current_time - p.arrival_time;
        }

        // Determine execution time
        int q_quantum = quanta[active_queue];
        int exec_time;

        if (active_queue == num_queues - 1) {
            // Lowest queue: FCFS — run to completion
            exec_time = p.remaining_time;
        } else {
            exec_time = std::min(q_quantum, p.remaining_time);
        }

        timeline.emplace_back(p.pid, current_time, current_time + exec_time);
        current_time     += exec_time;
        p.remaining_time -= exec_time;

        // Enqueue newly arrived processes into Q0
        while (next_idx < n &&
               processes[sorted_indices[next_idx]].arrival_time
                   <= current_time) {
            int pi = sorted_indices[next_idx];
            queues[0].push_back(pi);
            processes[pi].queue_level = 0;
            next_idx++;
        }

        // Aging: promote processes that have waited too long
        for (int q = 1; q < num_queues; q++) {
            for (auto it = queues[q].begin(); it != queues[q].end(); ) {
                wait_counter[*it] += exec_time;
                if (wait_counter[*it] >= aging_threshold) {
                    int pi = *it;
                    it = queues[q].erase(it);
                    queues[q - 1].push_back(pi);
                    processes[pi].queue_level = q - 1;
                    wait_counter[pi] = 0;
                } else {
                    ++it;
                }
            }
        }

        // Process completion or demotion
        if (p.remaining_time == 0) {
            p.completion_time   = current_time;
            p.turnaround_time   = p.completion_time - p.arrival_time;
            p.wait_time         = p.turnaround_time - p.burst_time;
            p.state             = ProcessState::TERMINATED;
            completed++;
        } else {
            // Demote to next queue (clamped to last queue)
            int next_queue = std::min(active_queue + 1, num_queues - 1);
            queues[next_queue].push_back(idx);
            p.queue_level     = next_queue;
            wait_counter[idx] = 0;
        }
    }

    return timeline;
}


/* =========================================================================
 *  Factory Helper — Create a scheduler by menu choice number
 * ========================================================================= */
std::unique_ptr<Scheduler> createScheduler(int choice, int quantum) {
    switch (choice) {
        case 1: return std::make_unique<FCFSScheduler>();
        case 2: return std::make_unique<SJFScheduler>();
        case 3: return std::make_unique<SRTFScheduler>();
        case 4: return std::make_unique<RoundRobinScheduler>(quantum);
        case 5: return std::make_unique<PriorityScheduler>(false);
        case 6: return std::make_unique<PriorityScheduler>(true);
        case 7: return std::make_unique<MLFQScheduler>();
        default: return nullptr;
    }
}
