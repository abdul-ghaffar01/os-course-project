/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  ui.cpp — Interactive terminal UI with ANSI colors and box-drawing
 * ============================================================================
 */

#include "ui.h"
#include "utils.h"
#include <iostream>
#include <iomanip>
#include <sstream>

/* ── Application Banner ───────────────────────────────────────────────────── */
void UI::showBanner() {
    std::cout << "\n";
    std::cout << BOLD << CYAN;
    std::cout << "  ╔═══════════════════════════════════════════════════════════════════════╗\n";
    std::cout << "  ║                                                                       ║\n";
    std::cout << "  ║" << YELLOW
              << "     ██████╗ ███████╗    ███████╗ ██████╗██╗  ██╗███████╗██████╗       " << CYAN << "║\n";
    std::cout << "  ║" << YELLOW
              << "    ██╔═══██╗██╔════╝    ██╔════╝██╔════╝██║  ██║██╔════╝██╔══██╗      " << CYAN << "║\n";
    std::cout << "  ║" << YELLOW
              << "    ██║   ██║███████╗    ███████╗██║     ███████║█████╗  ██║  ██║      " << CYAN << "║\n";
    std::cout << "  ║" << YELLOW
              << "    ██║   ██║╚════██║    ╚════██║██║     ██╔══██║██╔══╝  ██║  ██║      " << CYAN << "║\n";
    std::cout << "  ║" << YELLOW
              << "    ╚██████╔╝███████║    ███████║╚██████╗██║  ██║███████╗██████╔╝      " << CYAN << "║\n";
    std::cout << "  ║" << YELLOW
              << "     ╚═════╝ ╚══════╝    ╚══════╝ ╚═════╝╚═╝  ╚═╝╚══════╝╚═════╝       " << CYAN << "║\n";
    std::cout << "  ║                                                                       ║\n";
    std::cout << "  ║" << WHITE
              << "         ⚡  Process Scheduling Simulator  ⚡                          " << CYAN << "║\n";
    std::cout << "  ║" << DIM << WHITE
              << "           Cross-Platform  •  Interactive  •  Visual                   " << RESET << BOLD << CYAN << "║\n";
    std::cout << "  ║                                                                       ║\n";
    std::cout << "  ╚═══════════════════════════════════════════════════════════════════════╝"
              << RESET << "\n\n";
}

/* ── Draw a box with title and items ──────────────────────────────────────── */
void UI::drawBox(const std::string& title,
                 const std::vector<std::string>& items,
                 const std::string& color) {
    int width = 50;

    // Top border
    std::cout << color << BOLD;
    std::cout << "  ╔";
    for (int i = 0; i < width; i++) std::cout << "═";
    std::cout << "╗\n";

    // Title
    int title_padding = width - static_cast<int>(title.length());
    int title_left    = title_padding / 2;
    int title_right   = title_padding - title_left;

    std::cout << "  ║" << RESET << BOLD << WHITE;
    for (int i = 0; i < title_left; i++) std::cout << " ";
    std::cout << title;
    for (int i = 0; i < title_right; i++) std::cout << " ";
    std::cout << color << BOLD << "║\n";

    // Separator
    std::cout << "  ╠";
    for (int i = 0; i < width; i++) std::cout << "═";
    std::cout << "╣\n";

    // Items
    for (size_t i = 0; i < items.size(); i++) {
        std::cout << "  ║" << RESET;

        // Determine item color based on position
        if (i < items.size() - 1) {
            std::cout << GREEN << "  " << std::to_string(i + 1) << ". "
                      << RESET << items[i];
            int used = 4 + static_cast<int>(std::to_string(i + 1).length())
                       + static_cast<int>(items[i].length());
            for (int j = used; j < width; j++) std::cout << " ";
        } else {
            // Last item (usually "Exit" or "Back") in red
            std::cout << RED << "  " << std::to_string(i + 1) << ". "
                      << RESET << items[i];
            int used = 4 + static_cast<int>(std::to_string(i + 1).length())
                       + static_cast<int>(items[i].length());
            for (int j = used; j < width; j++) std::cout << " ";
        }

        std::cout << color << BOLD << "║\n";
    }

    // Bottom border
    std::cout << "  ╚";
    for (int i = 0; i < width; i++) std::cout << "═";
    std::cout << "╝" << RESET << "\n";
}

/* ── Main Menu ────────────────────────────────────────────────────────────── */
int UI::showMainMenu() {
    drawBox("Main Menu", {
        "Add Processes Manually",
        "Generate Random Processes",
        "View Current Processes",
        "Select & Run Algorithm",
        "Compare All Algorithms",
        "Clear All Processes",
        "Exit"
    });

    return Utils::getIntInput("Select option", 1, 7);
}

/* ── Algorithm Selection Menu ─────────────────────────────────────────────── */
int UI::showAlgorithmMenu() {
    drawBox("Select Scheduling Algorithm", {
        "FCFS  (First Come First Serve)",
        "SJF   (Shortest Job First)",
        "SRTF  (Shortest Remaining Time First)",
        "Round Robin",
        "Priority Scheduling (Non-Preemptive)",
        "Priority Scheduling (Preemptive)",
        "Multilevel Feedback Queue (MLFQ)",
        "Back to Main Menu"
    }, MAGENTA);

    return Utils::getIntInput("Select algorithm", 1, 8);
}

/* ── Display process table ────────────────────────────────────────────────── */
void UI::showProcessTable(const std::vector<Process>& processes) {
    if (processes.empty()) {
        printWarning("No processes loaded. Add or generate processes first.");
        return;
    }

    printHeader("  Current Processes  ");
    std::cout << "\n";

    // Table header
    std::cout << BOLD << CYAN
              << "  ┌──────┬─────────┬───────┬──────────┐\n"
              << "  │ PID  │ Arrival │ Burst │ Priority │\n"
              << "  ├──────┼─────────┼───────┼──────────┤"
              << RESET << "\n";

    for (const auto& p : processes) {
        std::cout << CYAN << "  │" << RESET;
        std::cout << BOLD << YELLOW << " " << std::setw(4) << std::left
                  << p.name << RESET << CYAN << "│" << RESET;
        std::cout << " " << std::setw(7) << std::right << p.arrival_time
                  << CYAN << "│" << RESET;
        std::cout << " " << std::setw(5) << std::right << p.burst_time
                  << CYAN << "│" << RESET;
        std::cout << " " << std::setw(8) << std::right << p.priority
                  << CYAN << "│" << RESET;
        std::cout << "\n";
    }

    std::cout << CYAN
              << "  └──────┴─────────┴───────┴──────────┘"
              << RESET << "\n\n";
}

/* ── Styled output helpers ────────────────────────────────────────────────── */

void UI::printColored(const std::string& text, const std::string& color) {
    std::cout << color << text << RESET;
}

void UI::printHeader(const std::string& text) {
    int len = static_cast<int>(text.length());
    std::string border = Utils::repeat("━", len + 4);

    std::cout << BOLD << MAGENTA
              << "  ┏" << border << "┓\n"
              << "  ┃  " << WHITE << text << MAGENTA << "  ┃\n"
              << "  ┗" << border << "┛"
              << RESET << "\n";
}

void UI::printSuccess(const std::string& text) {
    std::cout << BOLD << GREEN << "  ✓ " << RESET << GREEN
              << text << RESET << "\n";
}

void UI::printError(const std::string& text) {
    std::cout << BOLD << RED << "  ✗ " << RESET << RED
              << text << RESET << "\n";
}

void UI::printWarning(const std::string& text) {
    std::cout << BOLD << YELLOW << "  ⚠ " << RESET << YELLOW
              << text << RESET << "\n";
}

void UI::printDivider() {
    std::cout << DIM << "  "
              << Utils::repeat("─", 60)
              << RESET << "\n";
}
