#ifndef ANTICHEATING_H
#define ANTICHEATING_H

#include "Models.h"
#include <string>
#include <vector>

class AntiCheating {
private:
    int focusLossCount;
    const int maxFocusLossAllowed = 3;
    std::vector<std::string> violationLogs;

    // Platform-specific helper to check if console window is active
    bool isConsoleActive();

public:
    AntiCheating();

    // Reset warnings for a new test
    void reset();

    // Shuffling algorithms
    void shuffleExamQuestions(std::vector<Question>& questions);
    Question shuffleQuestionOptions(const Question& question);

    // Monitoring loop for keystroke inputs + focus loss checking
    // Returns selected answer ('A', 'B', 'C', 'D'), '\0' for timeout, or '\xFF' for disqualification
    char getSecureInput(int timeLimitSeconds);

    // Get proctor statistics
    int getFocusLossCount() const;
    std::string getCheatingStatus() const;
    std::vector<std::string> getViolations() const;
    void addViolation(const std::string& description);
};

#endif // ANTICHEATING_H
