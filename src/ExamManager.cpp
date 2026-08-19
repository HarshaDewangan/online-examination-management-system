#include "ExamManager.h"
#include "UIHelper.h"
#include <iostream>
#include <fstream>
#include <chrono>
#include <cmath>
#include <algorithm>

ExamManager::ExamManager(Database& database) : db(database), antiCheat() {}

void ExamManager::createExam(const Exam& exam) {
    db.addExam(exam);
}

std::vector<Exam> ExamManager::getAllExams() {
    return db.loadExams();
}

bool ExamManager::deleteExam(const std::string& examId) {
    auto exams = db.loadExams();
    auto it = std::remove_if(exams.begin(), exams.end(), [&](const Exam& e) {
        return e.examId == examId;
    });
    if (it != exams.end()) {
        exams.erase(it, exams.end());
        db.saveExams(exams);
        return true;
    }
    return false;
}

std::vector<Result> ExamManager::getAllResults() {
    return db.loadResults();
}

std::vector<Exam> ExamManager::getAvailableExamsForStudent(const std::string& username) {
    auto exams = db.loadExams();
    auto results = db.loadResults();
    std::vector<Exam> available;

    for (const auto& exam : exams) {
        // Check if student already took it
        bool alreadyTaken = false;
        for (const auto& r : results) {
            if (r.username == username && r.examId == exam.examId) {
                alreadyTaken = true;
                break;
            }
        }
        if (!alreadyTaken) {
            available.push_back(exam);
        }
    }
    return available;
}

std::vector<Result> ExamManager::getStudentResults(const std::string& username) {
    auto allResults = db.loadResults();
    std::vector<Result> studentResults;
    for (const auto& r : allResults) {
        if (r.username == username) {
            studentResults.push_back(r);
        }
    }
    return studentResults;
}

bool ExamManager::isExamActive(const Exam& exam) {
    std::time_t now = std::time(nullptr);
    return (now >= exam.startTime && now <= exam.endTime);
}

void ExamManager::runExam(const std::string& examId, const std::string& username) {
    auto exams = db.loadExams();
    Exam selectedExam;
    bool found = false;
    for (const auto& e : exams) {
        if (e.examId == examId) {
            selectedExam = e;
            found = true;
            break;
        }
    }

    if (!found) {
        std::cout << UI::RED << "Exam not found!" << UI::RESET << std::endl;
        UI::showPressEnterToContinue();
        return;
    }

    // Double check if already taken
    auto results = db.loadResults();
    for (const auto& r : results) {
        if (r.username == username && r.examId == examId) {
            std::cout << UI::RED << "Access Denied: You have already taken this exam!" << UI::RESET << std::endl;
            UI::showPressEnterToContinue();
            return;
        }
    }

    // Check date/time constraint
    if (!isExamActive(selectedExam)) {
        UI::printHeader("Exam Out of Schedule");
        std::vector<std::string> lines = {
            "Exam is not active at the current time.",
            "Scheduled Start: " + UI::formatTime(selectedExam.startTime),
            "Scheduled End:   " + UI::formatTime(selectedExam.endTime),
            "Current Time:    " + UI::formatTime(std::time(nullptr))
        };
        UI::drawBox("SCHEDULE WARNING", lines, UI::YELLOW);
        UI::showPressEnterToContinue();
        return;
    }

    // Disclaimer and rules screen
    UI::printHeader("PROCTORING SYSTEM ENGAGED");
    std::vector<std::string> instructions = {
        "Exam: " + selectedExam.title,
        "Duration: " + std::to_string(selectedExam.durationMinutes) + " minutes",
        "Total Questions: " + std::to_string(selectedExam.questions.size()),
        "",
        "CRITICAL SECURITY RULES:",
        "1. DO NOT SWITCH WINDOWS OR ALT-TAB (Window focus loss detection is active).",
        "2. If you lose window focus 3 times, you will be AUTOMATICALLY DISQUALIFIED.",
        "3. You cannot go back to previous questions once answered or skipped.",
        "4. Shuffling is active: Question and option order is unique to you.",
        "",
        "By pressing Enter, you agree to the proctoring rules."
    };
    UI::drawBox("EXAM RULES - PLEASE READ CAREFULLY", instructions, UI::RED);
    UI::showPressEnterToContinue();

    // Reset proctoring state
    antiCheat.reset();
    
    // Copy and randomize questions if required
    auto questions = selectedExam.questions;
    if (selectedExam.randomizeQuestions) {
        antiCheat.shuffleExamQuestions(questions);
    }

    auto examStartTime = std::chrono::system_clock::now();
    int totalDurationSeconds = selectedExam.durationMinutes * 60;
    
    std::vector<char> studentAnswers;
    std::vector<Question> presentedQuestions;

    bool disqualified = false;

    for (size_t i = 0; i < questions.size(); ++i) {
        // Calculate remaining seconds
        auto now = std::chrono::system_clock::now();
        int elapsed = static_cast<int>(std::chrono::duration_cast<std::chrono::seconds>(now - examStartTime).count());
        int remainingSeconds = totalDurationSeconds - elapsed;

        if (remainingSeconds <= 0) {
            std::cout << UI::RED << "\n[TIME EXPIRED] Exam time has ended!" << UI::RESET << std::endl;
            break;
        }

        // Shuffle options for this question
        Question currentQ = antiCheat.shuffleQuestionOptions(questions[i]);
        presentedQuestions.push_back(currentQ);

        // UI Header for Question
        UI::printHeader(selectedExam.title);
        std::cout << UI::BOLD << "Question " << (i + 1) << " of " << questions.size() << UI::RESET << "\n";
        std::cout << "Time Remaining: " << (remainingSeconds / 60) << "m " << (remainingSeconds % 60) << "s\n";
        std::cout << std::string(40, '-') << "\n\n";

        std::cout << UI::WHITE << currentQ.questionText << UI::RESET << "\n\n";
        std::cout << "  A) " << currentQ.options[0] << "\n";
        std::cout << "  B) " << currentQ.options[1] << "\n";
        std::cout << "  C) " << currentQ.options[2] << "\n";
        std::cout << "  D) " << currentQ.options[3] << "\n\n";

        // Get Secure Input
        char answer = antiCheat.getSecureInput(remainingSeconds);

        if (answer == '\xFF') {
            disqualified = true;
            break;
        }

        studentAnswers.push_back(answer);
    }

    UI::clearScreen();
    UI::printLogo();
    UI::printLoadingBar("Securing Exam Paper and Calculating Score", 1500);

    // Score calculations
    int correctCount = 0;
    int answeredCount = 0;

    if (!disqualified) {
        for (size_t i = 0; i < studentAnswers.size(); ++i) {
            char ans = studentAnswers[i];
            if (ans >= 'A' && ans <= 'D') {
                answeredCount++;
                int optionIdx = ans - 'A';
                if (optionIdx == presentedQuestions[i].correctOptionIndex) {
                    correctCount++;
                }
            }
        }
    }

    double percentage = 0.0;
    if (!presentedQuestions.empty() && !disqualified) {
        percentage = (double)correctCount / presentedQuestions.size() * 100.0;
    }

    // Result compilation
    Result res;
    res.username = username;
    res.examId = examId;
    res.examTitle = selectedExam.title;
    res.totalQuestions = static_cast<int>(selectedExam.questions.size());
    res.correctAnswers = disqualified ? 0 : correctCount;
    res.percentage = disqualified ? 0.0 : std::round(percentage * 100.0) / 100.0;
    res.timestamp = std::time(nullptr);
    res.focusLossCount = antiCheat.getFocusLossCount();
    res.cheatingStatus = disqualified ? "Disqualified-Cheated" : antiCheat.getCheatingStatus();

    db.addResult(res);

    // Save detailed proctoring logs to a separate file (e.g. data/proctor_logs.txt)
    if (antiCheat.getFocusLossCount() > 0) {
        std::ofstream pLog("data/cheating_logs.txt", std::ios::app);
        if (pLog.is_open()) {
            pLog << "===========================================\n";
            pLog << "Student: " << username << "\n";
            pLog << "Exam:    " << selectedExam.title << " (" << examId << ")\n";
            pLog << "Time:    " << UI::formatTime(res.timestamp) << "\n";
            pLog << "Status:  " << res.cheatingStatus << "\n";
            pLog << "Focus Loss Count: " << res.focusLossCount << "\n";
            pLog << "Violations Log:\n";
            for (const auto& log : antiCheat.getViolations()) {
                pLog << "  " << log << "\n";
            }
            pLog << "===========================================\n\n";
        }
    }

    // Results Summary Screen
    UI::printHeader("Exam Results Summary");
    std::vector<std::string> summaryLines;

    if (disqualified) {
        summaryLines = {
            "EXAM STATUS: DISQUALIFIED",
            "Reason: Window focus lost 3 times (Cheating detected).",
            "Score: 0.00% (0 / " + std::to_string(res.totalQuestions) + " correct)",
            "Cheating logs have been permanently recorded and sent to Admin."
        };
        UI::drawBox("DISQUALIFICATION NOTICE", summaryLines, UI::RED);
    } else {
        std::string statusColor = UI::GREEN;
        if (res.cheatingStatus == "Flagged-Suspicious") {
            statusColor = UI::YELLOW;
        }

        summaryLines = {
            "Exam: " + res.examTitle,
            "Total Questions: " + std::to_string(res.totalQuestions),
            "Correct Answers: " + std::to_string(res.correctAnswers),
            "Final Percentage: " + std::to_string(res.percentage) + "%",
            "Proctoring Status: " + res.cheatingStatus,
            "Focus Loss Events: " + std::to_string(res.focusLossCount)
        };

        if (res.cheatingStatus == "Flagged-Suspicious") {
            summaryLines.push_back("");
            summaryLines.push_back("WARNING: Focus loss events were recorded during your exam.");
            summaryLines.push_back("Admin will review your proctoring logs.");
        }

        UI::drawBox("RESULTS", summaryLines, statusColor);
    }

    UI::showPressEnterToContinue();
}
