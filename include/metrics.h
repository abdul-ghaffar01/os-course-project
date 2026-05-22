/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  metrics.h — Performance metrics calculation and display
 * ============================================================================
 */

#ifndef METRICS_H
#define METRICS_H

#include "process.h"
#include <vector>
#include <string>
#include <utility>

/* ── Aggregate Schedule Metrics ───────────────────────────────────────────── */
struct ScheduleMetrics {
    double avg_waiting_time;
    double avg_turnaround_time;
    double avg_response_time;
    double cpu_utilization;     // Percentage (0–100)
    double throughput;          // Processes per time unit
    int    total_time;          // Total schedule duration
    int    idle_time;           // Total CPU idle time
};

/* ── Metrics Calculator ───────────────────────────────────────────────────── */
class MetricsCalculator {
public:
    /** Calculate aggregate metrics from scheduled processes and timeline. */
    static ScheduleMetrics calculate(const std::vector<Process>& processes,
                                     const std::vector<ExecutionEvent>& timeline);

    /** Display a per-process metrics table with colors. */
    static void displayProcessTable(const std::vector<Process>& processes);

    /** Display aggregate metrics summary. */
    static void displayMetrics(const ScheduleMetrics& metrics);

    /** Display a side-by-side comparison of multiple algorithms. */
    static void displayComparison(
        const std::vector<std::pair<std::string, ScheduleMetrics>>& results);
};

#endif // METRICS_H
