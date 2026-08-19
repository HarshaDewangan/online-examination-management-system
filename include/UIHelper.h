#ifndef UIHELPER_H
#define UIHELPER_H

#include <string>
#include <vector>
#include <ctime>

namespace UI {
    // Colors
    const std::string RESET   = "\033[0m";
    const std::string BOLD    = "\033[1m";
    const std::string RED     = "\033[31m";
    const std::string GREEN   = "\033[32m";
    const std::string YELLOW  = "\033[33m";
    const std::string BLUE    = "\033[34m";
    const std::string MAGENTA = "\033[35m";
    const std::string CYAN    = "\033[36m";
    const std::string WHITE   = "\033[37m";

    // Functions
    void initConsole();
    void clearScreen();
    void printHeader(const std::string& title);
    void printFooter();
    void printLoadingBar(const std::string& message = "Loading", int durationMs = 1000);
    
    // Draw layout boxes
    void drawBox(const std::string& title, const std::vector<std::string>& lines, const std::string& color = CYAN);
    void drawMenu(const std::string& title, const std::vector<std::string>& options);
    
    // Inputs
    std::string getPasswordInput(const std::string& prompt);
    std::string getRequiredStringInput(const std::string& prompt);
    int getIntegerInput(const std::string& prompt, int minVal, int maxVal);
    bool getConfirmInput(const std::string& prompt);
    
    // Help and utilities
    void showPressEnterToContinue();
    void printLogo();
    std::string formatTime(time_t timestamp);
}

#endif // UIHELPER_H
