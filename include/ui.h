/*
 * ============================================================================
 *  OS Process Scheduling Simulator
 *  ui.h — Interactive terminal UI with ANSI colors and box-drawing
 * ============================================================================
 */

#ifndef UI_H
#define UI_H

#include "process.h"
#include <vector>
#include <string>

namespace UI {

    /* ── ANSI Escape Codes ────────────────────────────────────────────────── */
    const std::string RESET     = "\033[0m";
    const std::string BOLD      = "\033[1m";
    const std::string DIM       = "\033[2m";
    const std::string ITALIC    = "\033[3m";
    const std::string UNDERLINE = "\033[4m";

    /* ── Foreground Colors ────────────────────────────────────────────────── */
    const std::string RED       = "\033[31m";
    const std::string GREEN     = "\033[32m";
    const std::string YELLOW    = "\033[33m";
    const std::string BLUE      = "\033[34m";
    const std::string MAGENTA   = "\033[35m";
    const std::string CYAN      = "\033[36m";
    const std::string WHITE     = "\033[37m";
    const std::string GRAY      = "\033[90m";

    /* ── Background Colors ────────────────────────────────────────────────── */
    const std::string BG_RED     = "\033[41m";
    const std::string BG_GREEN   = "\033[42m";
    const std::string BG_YELLOW  = "\033[43m";
    const std::string BG_BLUE    = "\033[44m";
    const std::string BG_MAGENTA = "\033[45m";
    const std::string BG_CYAN    = "\033[46m";

    /* ── UI Components ────────────────────────────────────────────────────── */

    /** Show the application banner/logo. */
    void showBanner();

    /** Display the main menu and return user's choice. */
    int showMainMenu();

    /** Display the algorithm selection menu and return user's choice. */
    int showAlgorithmMenu();

    /** Display a formatted table of processes. */
    void showProcessTable(const std::vector<Process>& processes);

    /** Draw a box with title and menu items using box-drawing characters. */
    void drawBox(const std::string& title,
                 const std::vector<std::string>& items,
                 const std::string& color = CYAN);

    /** Print colored text. */
    void printColored(const std::string& text, const std::string& color);

    /** Print a styled section header. */
    void printHeader(const std::string& text);

    /** Print a success message. */
    void printSuccess(const std::string& text);

    /** Print an error message. */
    void printError(const std::string& text);

    /** Print a warning message. */
    void printWarning(const std::string& text);

    /** Print a horizontal divider line. */
    void printDivider();

} // namespace UI

#endif // UI_H
