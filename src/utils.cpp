/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  utils.cpp — Utility function implementations
 * ============================================================================
 */

#include "utils.h"
#include "ui.h"
#include <iostream>
#include <random>
#include <limits>
#include <sstream>
#include <chrono>

/* ── Clear terminal screen ────────────────────────────────────────────────── */
void Utils::clearScreen() {
    // ANSI escape: clear screen and move cursor to top-left
    // Works on macOS, Linux, and most modern terminal emulators
    std::cout << "\033[2J\033[H" << std::flush;
}

/* ── Generate random processes ────────────────────────────────────────────── */
std::vector<Process> Utils::generateRandomProcesses(
    int count, int max_burst, int max_arrival, int max_priority)
{
    // Seed with high-resolution clock for better randomness
    auto seed = static_cast<unsigned>(
        std::chrono::high_resolution_clock::now().time_since_epoch().count());
    std::mt19937 rng(seed);

    std::uniform_int_distribution<int> burst_dist(1, max_burst);
    std::uniform_int_distribution<int> arrival_dist(0, max_arrival);
    std::uniform_int_distribution<int> priority_dist(1, max_priority);

    std::vector<Process> processes;
    processes.reserve(count);

    for (int i = 1; i <= count; i++) {
        processes.emplace_back(
            i,
            arrival_dist(rng),
            burst_dist(rng),
            priority_dist(rng)
        );
    }

    return processes;
}

/* ── Get validated integer input ──────────────────────────────────────────── */
int Utils::getIntInput(const std::string& prompt, int min, int max) {
    int value;
    while (true) {
        std::cout << UI::BOLD << UI::CYAN << "  ▸ " << UI::RESET
                  << prompt << ": ";
        std::string line;
        std::getline(std::cin, line);

        std::istringstream iss(line);
        if (iss >> value && value >= min && value <= max) {
            return value;
        }

        UI::printError("Invalid input. Please enter a number between "
                       + std::to_string(min) + " and " + std::to_string(max));
    }
}

/* ── Press Enter to continue ──────────────────────────────────────────────── */
void Utils::pressEnterToContinue() {
    std::cout << "\n  " << UI::DIM << "Press Enter to continue..."
              << UI::RESET;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    // If the previous read left something, just get a line
    // std::string dummy;
    // std::getline(std::cin, dummy);
}

/* ── Repeat a string N times ──────────────────────────────────────────────── */
std::string Utils::repeat(const std::string& str, int times) {
    std::string result;
    result.reserve(str.size() * times);
    for (int i = 0; i < times; i++) {
        result += str;
    }
    return result;
}
