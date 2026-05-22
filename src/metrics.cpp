/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  metrics.cpp — Performance metrics calculation and display
 * ============================================================================
 */

#include "metrics.h"
#include "ui.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <algorithm>
#include <cmath>

/* ── Calculate aggregate metrics ──────────────────────────────────────────── */
ScheduleMetrics MetricsCalculator::calculate(
    const std::vector<Process>& processes,
    const std::vector<ExecutionEvent>& timeline)
{
    ScheduleMetrics m{};
    int n = static_cast<int>(processes.size());

    if (n == 0) return m;

    double total_wait = 0, total_tat = 0, total_resp = 0;

    for (const auto& p : processes) {
        total_wait += p.wait_time;
        total_tat  += p.turnaround_time;
        total_resp += (p.response_time >= 0 ? p.response_time : 0);
    }

    m.avg_waiting_time    = total_wait / n;
    m.avg_turnaround_time = total_tat  / n;
    m.avg_response_time   = total_resp / n;

    // Calculate total time and idle time from timeline
    if (!timeline.empty()) {
        m.total_time = timeline.back().end_time - timeline.front().start_time;
        m.idle_time  = 0;
        for (const auto& event : timeline) {
            if (event.pid == -1) {
                m.idle_time += event.end_time - event.start_time;
            }
        }
    } else {
        m.total_time = 0;
        m.idle_time  = 0;
    }

    m.cpu_utilization = (m.total_time > 0)
        ? ((m.total_time - m.idle_time) * 100.0 / m.total_time)
        : 0.0;

    m.throughput = (m.total_time > 0)
        ? (static_cast<double>(n) / m.total_time)
        : 0.0;

    return m;
}

/* ── Display per-process metrics table ────────────────────────────────────── */
void MetricsCalculator::displayProcessTable(
    const std::vector<Process>& processes)
{
    std::cout << "\n";
    UI::printHeader("  Per-Process Metrics  ");
    std::cout << "\n";

    // Table header
    std::cout << UI::BOLD << UI::CYAN
              << "  ┌──────┬─────────┬───────┬──────────┬──────────┬────────┬──────────┬──────────┐\n"
              << "  │ PID  │ Arrival │ Burst │ Priority │  Start   │  End   │   Wait   │   TAT    │\n"
              << "  ├──────┼─────────┼───────┼──────────┼──────────┼────────┼──────────┼──────────┤"
              << UI::RESET << "\n";

    for (const auto& p : processes) {
        std::cout << UI::CYAN << "  │" << UI::RESET;

        // PID
        std::cout << UI::BOLD << UI::YELLOW << " " << std::setw(4) << std::left
                  << p.name << UI::RESET << UI::CYAN << "│" << UI::RESET;

        // Arrival
        std::cout << " " << std::setw(7) << std::right << p.arrival_time
                  << UI::CYAN << "│" << UI::RESET;

        // Burst
        std::cout << " " << std::setw(5) << std::right << p.burst_time
                  << UI::CYAN << "│" << UI::RESET;

        // Priority
        std::cout << " " << std::setw(8) << std::right << p.priority
                  << UI::CYAN << "│" << UI::RESET;

        // Start
        std::cout << " " << std::setw(8) << std::right
                  << (p.start_time >= 0 ? std::to_string(p.start_time) : "-")
                  << UI::CYAN << "│" << UI::RESET;

        // Completion
        std::cout << " " << std::setw(6) << std::right << p.completion_time
                  << UI::CYAN << "│" << UI::RESET;

        // Wait
        std::string wait_color = (p.wait_time > 10) ? UI::RED :
                                 (p.wait_time > 5)  ? UI::YELLOW : UI::GREEN;
        std::cout << wait_color << " " << std::setw(8) << std::right
                  << p.wait_time << UI::RESET << UI::CYAN << "│" << UI::RESET;

        // Turnaround
        std::cout << " " << std::setw(8) << std::right << p.turnaround_time
                  << UI::CYAN << "│" << UI::RESET;

        std::cout << "\n";
    }

    // Bottom border
    std::cout << UI::CYAN
              << "  └──────┴─────────┴───────┴──────────┴──────────┴────────┴──────────┴──────────┘"
              << UI::RESET << "\n\n";
}

/* ── Display aggregate metrics ────────────────────────────────────────────── */
void MetricsCalculator::displayMetrics(const ScheduleMetrics& metrics) {
    UI::printHeader("  Aggregate Metrics  ");
    std::cout << "\n";

    auto printMetric = [](const std::string& label, double value,
                          const std::string& unit, const std::string& color) {
        std::cout << "  " << UI::BOLD << color << "  ▸ " << UI::RESET
                  << std::setw(28) << std::left << label
                  << UI::BOLD << color
                  << std::fixed << std::setprecision(2) << value
                  << " " << unit << UI::RESET << "\n";
    };

    printMetric("Avg Waiting Time",    metrics.avg_waiting_time,
                "time units", UI::YELLOW);
    printMetric("Avg Turnaround Time", metrics.avg_turnaround_time,
                "time units", UI::CYAN);
    printMetric("Avg Response Time",   metrics.avg_response_time,
                "time units", UI::MAGENTA);
    printMetric("CPU Utilization",     metrics.cpu_utilization,
                "%", UI::GREEN);
    printMetric("Throughput",          metrics.throughput,
                "proc/unit", UI::BLUE);
    printMetric("Total Schedule Time", static_cast<double>(metrics.total_time),
                "time units", UI::WHITE);
    printMetric("Total Idle Time",     static_cast<double>(metrics.idle_time),
                "time units", UI::RED);
    std::cout << "\n";
}

/* ── Display comparison across algorithms ─────────────────────────────────── */
void MetricsCalculator::displayComparison(
    const std::vector<std::pair<std::string, ScheduleMetrics>>& results)
{
    std::cout << "\n";
    UI::printHeader("  Algorithm Comparison  ");
    std::cout << "\n";

    // Header
    std::cout << UI::BOLD << UI::CYAN
              << "  ┌────────────────────────────────────────┬──────────┬──────────┬──────────┬─────────┬───────────┐\n"
              << "  │ Algorithm                              │ Avg Wait │ Avg TAT  │ Avg Resp │ CPU Utl │ Thrghput  │\n"
              << "  ├────────────────────────────────────────┼──────────┼──────────┼──────────┼─────────┼───────────┤"
              << UI::RESET << "\n";

    // Find best values for highlighting
    double min_wait = 1e9, min_tat = 1e9, min_resp = 1e9;
    double max_cpu = 0, max_thr = 0;
    for (const auto& [name, m] : results) {
        min_wait = std::min(min_wait, m.avg_waiting_time);
        min_tat  = std::min(min_tat,  m.avg_turnaround_time);
        min_resp = std::min(min_resp, m.avg_response_time);
        max_cpu  = std::max(max_cpu,  m.cpu_utilization);
        max_thr  = std::max(max_thr,  m.throughput);
    }

    for (const auto& [name, m] : results) {
        std::cout << UI::CYAN << "  │" << UI::RESET;

        // Algorithm name
        std::cout << UI::BOLD << " " << std::setw(38) << std::left << name
                  << UI::RESET << UI::CYAN << "│" << UI::RESET;

        // Avg Wait (highlight best)
        std::string wc = (std::abs(m.avg_waiting_time - min_wait) < 0.01)
                         ? UI::GREEN : "";
        std::cout << wc << std::fixed << std::setprecision(2)
                  << std::setw(9) << std::right << m.avg_waiting_time
                  << UI::RESET << UI::CYAN << "│" << UI::RESET;

        // Avg TAT
        std::string tc = (std::abs(m.avg_turnaround_time - min_tat) < 0.01)
                         ? UI::GREEN : "";
        std::cout << tc << std::setw(9) << std::right << m.avg_turnaround_time
                  << UI::RESET << UI::CYAN << "│" << UI::RESET;

        // Avg Resp
        std::string rc = (std::abs(m.avg_response_time - min_resp) < 0.01)
                         ? UI::GREEN : "";
        std::cout << rc << std::setw(9) << std::right << m.avg_response_time
                  << UI::RESET << UI::CYAN << "│" << UI::RESET;

        // CPU Utilization
        std::string cc = (std::abs(m.cpu_utilization - max_cpu) < 0.01)
                         ? UI::GREEN : "";
        std::cout << cc << std::setw(7) << std::right << m.cpu_utilization << "%"
                  << UI::RESET << UI::CYAN << "│" << UI::RESET;

        // Throughput
        std::string thc = (std::abs(m.throughput - max_thr) < 0.01)
                          ? UI::GREEN : "";
        std::cout << thc << std::setw(9) << std::right << m.throughput
                  << UI::RESET << UI::CYAN << " │" << UI::RESET;

        std::cout << "\n";
    }

    // Bottom border
    std::cout << UI::CYAN
              << "  └────────────────────────────────────────┴──────────┴──────────┴──────────┴─────────┴───────────┘"
              << UI::RESET << "\n";

    std::cout << "\n  " << UI::DIM << "(Values in "
              << UI::GREEN << "green" << UI::RESET << UI::DIM
              << " indicate the best performing algorithm for that metric)"
              << UI::RESET << "\n\n";
}
