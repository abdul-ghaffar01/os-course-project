/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  gantt_chart.h — ASCII Gantt chart renderer with ANSI colors
 * ============================================================================
 */

#ifndef GANTT_CHART_H
#define GANTT_CHART_H

#include "process.h"
#include <vector>
#include <string>

class GanttChart {
public:
    /**
     * Render a colored ASCII Gantt chart from a scheduling timeline.
     * Each process gets a unique background color; idle slots are gray.
     * Time labels are shown below the chart.
     */
    static void render(const std::vector<ExecutionEvent>& timeline,
                       const std::vector<Process>& processes);

private:
    /** Get ANSI background color code for a given process ID. */
    static std::string getProcessColor(int pid);

    /** Get display label for a process (e.g., "P1", "IDLE"). */
    static std::string getProcessLabel(int pid, const std::vector<Process>& processes);
};

#endif // GANTT_CHART_H
