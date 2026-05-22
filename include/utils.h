/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  utils.h — Utility functions (random generation, input helpers, etc.)
 * ============================================================================
 */

#ifndef UTILS_H
#define UTILS_H

#include "process.h"
#include <vector>
#include <string>

namespace Utils {

    /** Clear terminal screen (ANSI escape — works on macOS & Linux). */
    void clearScreen();

    /**
     * Generate a set of random processes.
     * @param count       Number of processes to generate
     * @param max_burst   Maximum burst time
     * @param max_arrival Maximum arrival time
     * @param max_priority Maximum priority value
     * @return Vector of randomly generated processes
     */
    std::vector<Process> generateRandomProcesses(
        int count,
        int max_burst = 20,
        int max_arrival = 15,
        int max_priority = 10
    );

    /**
     * Get validated integer input from user.
     * @param prompt Prompt message to display
     * @param min    Minimum acceptable value
     * @param max    Maximum acceptable value
     * @return Validated integer
     */
    int getIntInput(const std::string& prompt, int min = 0, int max = 1000);

    /** Pause execution until user presses Enter. */
    void pressEnterToContinue();

    /** Repeat a string a given number of times. */
    std::string repeat(const std::string& str, int times);

} // namespace Utils

#endif // UTILS_H
