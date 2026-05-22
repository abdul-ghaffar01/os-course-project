/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  main.cpp — Entry point and main application loop
 *
 *  A cross-platform (macOS/Linux) interactive simulator for CPU scheduling
 *  algorithms. Supports manual and random process creation, algorithm
 *  selection, Gantt chart visualization, and side-by-side comparison.
 * ============================================================================
 */

#include "process.h"
#include "scheduler.h"
#include "gantt_chart.h"
#include "metrics.h"
#include "ui.h"
#include "utils.h"

#include <iostream>
#include <vector>
#include <memory>
#include <algorithm>

/* ── Run a single scheduling algorithm ────────────────────────────────────── */
static void runAlgorithm(std::unique_ptr<Scheduler>& scheduler,
                         std::vector<Process> processes) {
    // Work on a copy so original processes retain their input values
    UI::printDivider();
    std::cout << "\n";
    UI::printHeader("  " + scheduler->getName() + "  ");

    // Execute the scheduling algorithm
    std::vector<ExecutionEvent> timeline = scheduler->schedule(processes);

    // Display Gantt chart
    GanttChart::render(timeline, processes);

    // Display per-process metrics table
    MetricsCalculator::displayProcessTable(processes);

    // Calculate and display aggregate metrics
    ScheduleMetrics metrics = MetricsCalculator::calculate(processes, timeline);
    MetricsCalculator::displayMetrics(metrics);
}

/* ── Compare all algorithms on the same process set ───────────────────────── */
static void compareAllAlgorithms(const std::vector<Process>& processes) {
    UI::printDivider();
    std::cout << "\n";
    UI::printHeader("  Comparing All Algorithms  ");
    std::cout << "\n";

    std::vector<std::pair<std::string, ScheduleMetrics>> results;

    // Define all schedulers to compare
    std::vector<std::unique_ptr<Scheduler>> schedulers;
    schedulers.push_back(std::make_unique<FCFSScheduler>());
    schedulers.push_back(std::make_unique<SJFScheduler>());
    schedulers.push_back(std::make_unique<SRTFScheduler>());
    schedulers.push_back(std::make_unique<RoundRobinScheduler>(4));
    schedulers.push_back(std::make_unique<PriorityScheduler>(false));
    schedulers.push_back(std::make_unique<PriorityScheduler>(true));
    schedulers.push_back(std::make_unique<MLFQScheduler>());

    for (auto& sched : schedulers) {
        // Work on a fresh copy of processes for each algorithm
        std::vector<Process> procs = processes;

        std::vector<ExecutionEvent> timeline = sched->schedule(procs);
        ScheduleMetrics metrics =
            MetricsCalculator::calculate(procs, timeline);

        results.emplace_back(sched->getName(), metrics);

        // Show individual Gantt chart for each
        std::cout << "\n";
        UI::printColored("  ─── " + sched->getName() + " ───\n", UI::CYAN);
        GanttChart::render(timeline, procs);
    }

    // Show comparison table
    MetricsCalculator::displayComparison(results);
}

/* ── Add processes manually ───────────────────────────────────────────────── */
static void addProcessesManually(std::vector<Process>& processes) {
    UI::printHeader("  Add Processes Manually  ");
    std::cout << "\n";

    int count = Utils::getIntInput("How many processes to add?", 1, 20);

    int start_pid = processes.empty()
        ? 1
        : processes.back().pid + 1;

    for (int i = 0; i < count; i++) {
        std::cout << "\n";
        UI::printColored("  ── Process " + std::to_string(start_pid + i)
                         + " ──\n", UI::YELLOW);

        int arrival  = Utils::getIntInput("Arrival Time", 0, 100);
        int burst    = Utils::getIntInput("Burst Time",   1, 100);
        int priority = Utils::getIntInput("Priority (1=highest)", 1, 20);

        processes.emplace_back(start_pid + i, arrival, burst, priority);

        UI::printSuccess("Process P" + std::to_string(start_pid + i)
                         + " added successfully.");
    }

    std::cout << "\n";
    UI::printSuccess("Added " + std::to_string(count)
                     + " process(es). Total: "
                     + std::to_string(processes.size()));
}

/* ── Generate random processes ────────────────────────────────────────────── */
static void generateRandomProcesses(std::vector<Process>& processes) {
    UI::printHeader("  Generate Random Processes  ");
    std::cout << "\n";

    int count       = Utils::getIntInput("Number of processes",    2, 20);
    int max_burst   = Utils::getIntInput("Max burst time",         1, 50);
    int max_arrival = Utils::getIntInput("Max arrival time",       0, 30);
    int max_priority = Utils::getIntInput("Max priority value",    1, 20);

    processes = Utils::generateRandomProcesses(
        count, max_burst, max_arrival, max_priority);

    std::cout << "\n";
    UI::printSuccess("Generated " + std::to_string(count)
                     + " random processes.");
    std::cout << "\n";
    UI::showProcessTable(processes);
}

/* ══════════════════════════════════════════════════════════════════════════
 *  MAIN
 * ══════════════════════════════════════════════════════════════════════════ */
int main() {
    std::vector<Process> processes;
    bool running = true;

    Utils::clearScreen();
    UI::showBanner();

    while (running) {
        int choice = UI::showMainMenu();
        std::cout << "\n";

        switch (choice) {
            case 1: {
                // ── Add Processes Manually ──
                addProcessesManually(processes);
                Utils::pressEnterToContinue();
                Utils::clearScreen();
                UI::showBanner();
                break;
            }

            case 2: {
                // ── Generate Random Processes ──
                generateRandomProcesses(processes);
                Utils::pressEnterToContinue();
                Utils::clearScreen();
                UI::showBanner();
                break;
            }

            case 3: {
                // ── View Current Processes ──
                UI::showProcessTable(processes);
                Utils::pressEnterToContinue();
                Utils::clearScreen();
                UI::showBanner();
                break;
            }

            case 4: {
                // ── Select & Run Algorithm ──
                if (processes.empty()) {
                    UI::printWarning("No processes loaded. "
                                     "Add or generate processes first.");
                    Utils::pressEnterToContinue();
                    Utils::clearScreen();
                    UI::showBanner();
                    break;
                }

                int algo = UI::showAlgorithmMenu();
                if (algo == 8) {
                    Utils::clearScreen();
                    UI::showBanner();
                    break;
                }

                int quantum = 4;
                if (algo == 4) {
                    quantum = Utils::getIntInput(
                        "Enter time quantum for Round Robin", 1, 20);
                }

                auto scheduler = createScheduler(algo, quantum);
                if (scheduler) {
                    runAlgorithm(scheduler, processes);
                } else {
                    UI::printError("Invalid algorithm selection.");
                }

                Utils::pressEnterToContinue();
                Utils::clearScreen();
                UI::showBanner();
                break;
            }

            case 5: {
                // ── Compare All Algorithms ──
                if (processes.empty()) {
                    UI::printWarning("No processes loaded. "
                                     "Add or generate processes first.");
                    Utils::pressEnterToContinue();
                    Utils::clearScreen();
                    UI::showBanner();
                    break;
                }

                compareAllAlgorithms(processes);

                Utils::pressEnterToContinue();
                Utils::clearScreen();
                UI::showBanner();
                break;
            }

            case 6: {
                // ── Clear All Processes ──
                processes.clear();
                UI::printSuccess("All processes cleared.");
                Utils::pressEnterToContinue();
                Utils::clearScreen();
                UI::showBanner();
                break;
            }

            case 7: {
                // ── Exit ──
                running = false;
                std::cout << "\n";
                UI::printColored("  Goodbye! 👋\n\n", UI::CYAN);
                break;
            }

            default:
                UI::printError("Invalid option.");
                break;
        }
    }

    return 0;
}
