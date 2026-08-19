#include "UIHelper.h"
#include <iostream>
#include <iomanip>
#include <chrono>
#include <limits>
#include <sstream>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#else
#include <termios.h>
#include <unistd.h>
#endif

namespace UI {

    void initConsole() {
#ifdef _WIN32
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        if (hOut != INVALID_HANDLE_VALUE) {
            DWORD dwMode = 0;
            if (GetConsoleMode(hOut, &dwMode)) {
                dwMode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
                SetConsoleMode(hOut, dwMode);
            }
        }
#endif
    }

    void clearScreen() {
        std::cout << "\033[2J\033[1;1H";
    }

    void printLogo() {
        std::cout << CYAN << BOLD;
        std::cout << "=========================================================\n";
        std::cout << "   __  _  _  __    _  _  _  ____    ____  _  _  __   _   \n";
        std::cout << "  (  )( \\/ )(  )  ( \\( )( \\(  __)  (  __)( \\/ )(  ) ( )  \n";
        std::cout << "   )(  \\  /  )(    )  (  )  ( ) _)    ) _)  )  (  )(   )  \n";
        std::cout << "  (__)  \\/  (__)  (_)\\_)(_)\\_)(____)  (____)(_/\\_)(__)(_) \n";
        std::cout << "            ONLINE EXAMINATION PORTAL (SECURE)           \n";
        std::cout << "=========================================================\n";
        std::cout << RESET << std::endl;
    }

    void printHeader(const std::string& title) {
        clearScreen();
        printLogo();
        std::cout << MAGENTA << BOLD << " >>> " << title << " <<< " << RESET << "\n\n";
    }

    void printFooter() {
        std::cout << CYAN << "\n=========================================================\n" << RESET;
    }

    void printLoadingBar(const std::string& message, int durationMs) {
        int steps = 25;
        int stepMs = durationMs / steps;
        for (int i = 0; i <= steps; ++i) {
            std::cout << "\r" << CYAN << BOLD << message << " [";
            for (int j = 0; j < steps; ++j) {
                if (j < i) std::cout << "#";
                else std::cout << " ";
            }
            std::cout << "] " << (i * 100 / steps) << "%" << std::flush;
#ifdef _WIN32
            Sleep(stepMs);
#else
            usleep(stepMs * 1000);
#endif
        }
        std::cout << RESET << "\n\n";
    }

    void drawBox(const std::string& title, const std::vector<std::string>& lines, const std::string& color) {
        size_t maxWidth = title.length();
        for (const auto& line : lines) {
            if (line.length() > maxWidth) {
                maxWidth = line.length();
            }
        }
        maxWidth += 4; // Padding

        std::string border(maxWidth, '-');
        std::cout << color << "+" << border << "+" << RESET << "\n";
        
        // Print Title centered
        size_t titlePadLeft = (maxWidth - title.length()) / 2;
        size_t titlePadRight = maxWidth - title.length() - titlePadLeft;
        std::cout << color << "|" << RESET 
                  << std::string(titlePadLeft, ' ') << BOLD << title << RESET 
                  << std::string(titlePadRight, ' ') << color << "|" << RESET << "\n";
        
        std::cout << color << "+" << border << "+" << RESET << "\n";

        for (const auto& line : lines) {
            size_t padRight = maxWidth - line.length();
            std::cout << color << "|" << RESET << " " << line << std::string(padRight - 1, ' ') << color << "|" << RESET << "\n";
        }
        std::cout << color << "+" << border << "+" << RESET << "\n\n";
    }

    void drawMenu(const std::string& title, const std::vector<std::string>& options) {
        std::vector<std::string> lines;
        for (size_t i = 0; i < options.size(); ++i) {
            lines.push_back(std::to_string(i + 1) + ". " + options[i]);
        }
        drawBox(title, lines, BLUE);
    }

    std::string getPasswordInput(const std::string& prompt) {
        std::string password;
        std::cout << prompt;
#ifdef _WIN32
        char ch;
        while ((ch = static_cast<char>(_getch())) != '\r') {
            if (ch == '\b') { // backspace
                if (!password.empty()) {
                    std::cout << "\b \b";
                    password.pop_back();
                }
            } else if (ch == 27 || ch == 3) { // ESC or Ctrl+C
                // Do nothing or handle cancel
            } else {
                password.push_back(ch);
                std::cout << "*";
            }
        }
        std::cout << std::endl;
#else
        // Fallback for non-Windows systems
        termios oldt;
        tcgetattr(STDIN_FILENO, &oldt);
        termios newt = oldt;
        newt.c_lflag &= ~ECHO;
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
        std::getline(std::cin, password);
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        std::cout << std::endl;
#endif
        return password;
    }

    std::string getRequiredStringInput(const std::string& prompt) {
        std::string val;
        while (true) {
            std::cout << prompt;
            std::getline(std::cin, val);
            // Trim leading/trailing whitespace
            size_t start = val.find_first_not_of(" \t\r\n");
            size_t end = val.find_last_not_of(" \t\r\n");
            if (start != std::string::npos && end != std::string::npos) {
                return val.substr(start, end - start + 1);
            }
            std::cout << RED << "Input cannot be empty. Please try again." << RESET << std::endl;
        }
    }

    int getIntegerInput(const std::string& prompt, int minVal, int maxVal) {
        int val;
        while (true) {
            std::cout << prompt;
            if (std::cin >> val) {
                std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n'); // clear buffer
                if (val >= minVal && val <= maxVal) {
                    return val;
                }
                std::cout << RED << "Value must be between " << minVal << " and " << maxVal << "." << RESET << std::endl;
            } else {
                std::cin.clear();
                std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
                std::cout << RED << "Invalid input. Please enter a valid integer." << RESET << std::endl;
            }
        }
    }

    bool getConfirmInput(const std::string& prompt) {
        while (true) {
            std::cout << prompt << " (y/n): ";
            std::string ans;
            std::getline(std::cin, ans);
            if (!ans.empty()) {
                char firstChar = std::tolower(ans[0]);
                if (firstChar == 'y') return true;
                if (firstChar == 'n') return false;
            }
            std::cout << RED << "Please enter 'y' for Yes or 'n' for No." << RESET << std::endl;
        }
    }

    void showPressEnterToContinue() {
        std::cout << "\n" << YELLOW << "Press [Enter] to continue..." << RESET;
        std::cin.get();
    }

    std::string formatTime(time_t timestamp) {
        std::tm tm = {};
        std::tm* tm_ptr = std::localtime(&timestamp);
        if (tm_ptr) {
            tm = *tm_ptr;
        }
        char buffer[30];
        std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &tm);
        return std::string(buffer);
    }
}
