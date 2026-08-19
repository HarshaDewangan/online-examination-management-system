#include "AntiCheating.h"
#include <iostream>
#include <random>
#include <algorithm>
#include <chrono>

#ifdef _WIN32
#include <windows.h>
#include <conio.h>
#else
#include <unistd.h>
#define _kbhit() 0
#define _getch() 0
#endif

AntiCheating::AntiCheating() : focusLossCount(0) {}

void AntiCheating::reset() {
    focusLossCount = 0;
    violationLogs.clear();
}

bool AntiCheating::isConsoleActive() {
#ifdef _WIN32
    HWND consoleWindow = GetConsoleWindow();
    HWND foregroundWindow = GetForegroundWindow();
    // If foreground is null or doesn't match console, it lost focus
    if (consoleWindow == NULL) return true;
    return (consoleWindow == foregroundWindow);
#else
    return true; // Stub for other OS
#endif
}

void AntiCheating::shuffleExamQuestions(std::vector<Question>& questions) {
    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(questions.begin(), questions.end(), g);
}

Question AntiCheating::shuffleQuestionOptions(const Question& question) {
    Question shuffled = question;
    std::string correctText = question.options[question.correctOptionIndex];

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(shuffled.options.begin(), shuffled.options.end(), g);

    // Find new correct option index
    for (size_t i = 0; i < shuffled.options.size(); ++i) {
        if (shuffled.options[i] == correctText) {
            shuffled.correctOptionIndex = static_cast<int>(i);
            break;
        }
    }
    return shuffled;
}

char AntiCheating::getSecureInput(int timeLimitSeconds) {
    auto startTime = std::chrono::steady_clock::now();
    bool wasActive = true;
    int lastLoggedSecond = -1;

    // Display countdown initial line
    std::cout << "\n[Time remaining: " << timeLimitSeconds << "s] Choose option (A, B, C, D): " << std::flush;

    while (true) {
        auto now = std::chrono::steady_clock::now();
        int elapsed = static_cast<int>(std::chrono::duration_cast<std::chrono::seconds>(now - startTime).count());
        int remaining = timeLimitSeconds - elapsed;

        if (remaining <= 0) {
            std::cout << "\n\033[1;31m[TIMEOUT] Time is up for this question!\033[0m\n";
            return '\0'; // Timeout code
        }

        // Periodically update timer on screen if second changed
        if (remaining != lastLoggedSecond && remaining % 5 == 0) {
            // Update every 5 seconds to avoid spamming the console
            std::cout << " (Time left: " << remaining << "s)" << std::flush;
            lastLoggedSecond = remaining;
        }

        // Active focus monitoring (Windows API)
        bool active = isConsoleActive();
        if (!active && wasActive) {
            focusLossCount++;
            std::time_t curr = std::time(nullptr);
            std::string logMsg = "Focus lost at time offset " + std::to_string(elapsed) + "s";
            addViolation(logMsg);

            std::cout << "\n\a\033[1;31m";
            std::cout << "=========================================================\n";
            std::cout << "  WARNING: CHEATING DETECTED (WINDOW FOCUS LOST)        \n";
            std::cout << "  Please return to the exam console immediately!         \n";
            std::cout << "  Violation: " << focusLossCount << " / " << maxFocusLossAllowed << "\n";
            std::cout << "=========================================================\n";
            std::cout << "\033[0m" << std::flush;

            wasActive = false;

            if (focusLossCount >= maxFocusLossAllowed) {
                addViolation("Disqualified due to exceeding focus loss warnings limit.");
                std::cout << "\n\033[1;31;47m[TERMINATED] EXAM SHUTDOWN: DISQUALIFIED FOR CHEATING!\033[0m\n";
                return '\xFF'; // Disqualified code
            }
        } else if (active) {
            wasActive = true;
        }

        // Non-blocking keyboard hit detection
#ifdef _WIN32
        if (_kbhit()) {
            char key = static_cast<char>(_getch());
            char upperKey = std::toupper(key);
            if (upperKey == 'A' || upperKey == 'B' || upperKey == 'C' || upperKey == 'D') {
                std::cout << upperKey << "\n";
                return upperKey;
            } else if (key == '\r') {
                // Return carriage (Enter) to skip/submit blank
                std::cout << "[Skipped]\n";
                return ' ';
            }
        }
#else
        // Fallback for non-Windows (blocking input, timer checks are limited)
        std::string inputStr;
        std::getline(std::cin, inputStr);
        if (!inputStr.empty()) {
            char upperKey = std::toupper(inputStr[0]);
            if (upperKey == 'A' || upperKey == 'B' || upperKey == 'C' || upperKey == 'D') {
                return upperKey;
            }
        }
        return ' ';
#endif

#ifdef _WIN32
        Sleep(100);
#else
        usleep(100 * 1000);
#endif
    }
}

int AntiCheating::getFocusLossCount() const {
    return focusLossCount;
}

std::string AntiCheating::getCheatingStatus() const {
    if (focusLossCount == 0) return "Passed-Clean";
    if (focusLossCount < maxFocusLossAllowed) return "Flagged-Suspicious";
    return "Disqualified-Cheated";
}

std::vector<std::string> AntiCheating::getViolations() const {
    return violationLogs;
}

void AntiCheating::addViolation(const std::string& description) {
    std::time_t now = std::time(nullptr);
    std::tm tm = {};
    std::tm* tm_ptr = std::localtime(&now);
    if (tm_ptr) {
        tm = *tm_ptr;
    }
    char timeBuffer[20];
    std::strftime(timeBuffer, sizeof(timeBuffer), "%H:%M:%S", &tm);
    
    violationLogs.push_back("[" + std::string(timeBuffer) + "] " + description);
}
