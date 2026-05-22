/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  gantt_chart.cpp — Colored ASCII Gantt chart renderer
 * ============================================================================
 */

#include "gantt_chart.h"
#include "ui.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>

/* ── Color palette for process visualization ──────────────────────────────── */
static const std::string COLORS[] = {
    "\033[41m",   // Red background
    "\033[42m",   // Green background
    "\033[43m",   // Yellow background
    "\033[44m",   // Blue background
    "\033[45m",   // Magenta background
    "\033[46m",   // Cyan background
    "\033[100m",  // Bright Black background
    "\033[101m",  // Bright Red background
    "\033[102m",  // Bright Green background
    "\033[103m",  // Bright Yellow background
    "\033[104m",  // Bright Blue background
    "\033[105m",  // Bright Magenta background
};
static const int NUM_COLORS = 12;

/* ── Get background color for a process ID ────────────────────────────────── */
std::string GanttChart::getProcessColor(int pid) {
    if (pid <= 0) return "\033[100m";  // Gray for idle
    return COLORS[(pid - 1) % NUM_COLORS];
}

/* ── Get display label ────────────────────────────────────────────────────── */
std::string GanttChart::getProcessLabel(int pid,
                                         const std::vector<Process>& processes) {
    if (pid == -1) return "IDLE";
    for (const auto& p : processes) {
        if (p.pid == pid) return p.name;
    }
    return "P" + std::to_string(pid);
}

/* ── Render the Gantt chart ───────────────────────────────────────────────── */
void GanttChart::render(const std::vector<ExecutionEvent>& timeline,
                        const std::vector<Process>& processes) {
    if (timeline.empty()) return;

    std::cout << "\n";
    UI::printHeader("  Gantt Chart  ");
    std::cout << "\n";

    // Calculate widths — each time unit = 3 characters, minimum 4
    std::vector<int> widths;
    for (const auto& event : timeline) {
        int duration = event.end_time - event.start_time;
        int width = duration * 3;
        if (width < 4) width = 4;
        widths.push_back(width);
    }

    // ── Top border ───────────────────────────────────────────────────────
    std::cout << "  ┌";
    for (size_t i = 0; i < timeline.size(); i++) {
        for (int j = 0; j < widths[i]; j++) std::cout << "─";
        if (i < timeline.size() - 1) std::cout << "┬";
    }
    std::cout << "┐\n";

    // ── Process labels with colored backgrounds ──────────────────────────
    std::cout << "  │";
    for (size_t i = 0; i < timeline.size(); i++) {
        const auto& event = timeline[i];
        std::string label = getProcessLabel(event.pid, processes);
        std::string color = getProcessColor(event.pid);

        int padding   = widths[i] - static_cast<int>(label.length());
        int left_pad  = padding / 2;
        int right_pad = padding - left_pad;

        std::cout << color << "\033[1m\033[37m";  // Bold white text
        for (int j = 0; j < left_pad; j++) std::cout << " ";
        std::cout << label;
        for (int j = 0; j < right_pad; j++) std::cout << " ";
        std::cout << UI::RESET << "│";
    }
    std::cout << "\n";

    // ── Bottom border ────────────────────────────────────────────────────
    std::cout << "  └";
    for (size_t i = 0; i < timeline.size(); i++) {
        for (int j = 0; j < widths[i]; j++) std::cout << "─";
        if (i < timeline.size() - 1) std::cout << "┴";
    }
    std::cout << "┘\n";

    // ── Time labels ──────────────────────────────────────────────────────
    std::cout << "  ";
    for (size_t i = 0; i < timeline.size(); i++) {
        std::string time_str = std::to_string(timeline[i].start_time);
        std::cout << UI::DIM << time_str << UI::RESET;
        int remaining = widths[i] - static_cast<int>(time_str.length()) + 1;
        for (int j = 0; j < remaining; j++) std::cout << " ";
    }
    // Final time
    std::cout << UI::DIM << timeline.back().end_time << UI::RESET;
    std::cout << "\n\n";
}
