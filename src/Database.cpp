#include "Database.h"
#include <fstream>
#include <sstream>
#include <iostream>
#ifdef _WIN32
#include <direct.h> // for _mkdir
#else
#include <sys/stat.h> // for mkdir
#endif

Database::Database(const std::string& directory) : dataDir(directory) {
    usersFile = dataDir + "/users.txt";
    examsFile = dataDir + "/exams.txt";
    resultsFile = dataDir + "/results.txt";
    feedbackFile = dataDir + "/feedback.txt";
    ensureDirectoryExists();
}

void Database::ensureDirectoryExists() {
#ifdef _WIN32
    _mkdir(dataDir.c_str());
#else
    mkdir(dataDir.c_str(), 0777);
#endif
}

// User Operations
std::vector<User> Database::loadUsers() {
    std::vector<User> users;
    std::ifstream file(usersFile);
    if (!file.is_open()) return users;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto tokens = Serialization::split(line, '|');
        if (tokens.size() >= 4) {
            User user;
            user.username = Serialization::unescape(tokens[0]);
            user.passwordHash = Serialization::unescape(tokens[1]);
            user.role = stringToRole(tokens[2]);
            user.fullName = Serialization::unescape(tokens[3]);
            users.push_back(user);
        }
    }
    return users;
}

void Database::saveUsers(const std::vector<User>& users) {
    std::ofstream file(usersFile);
    if (!file.is_open()) return;

    for (const auto& user : users) {
        file << Serialization::escape(user.username) << "|"
             << Serialization::escape(user.passwordHash) << "|"
             << roleToString(user.role) << "|"
             << Serialization::escape(user.fullName) << "\n";
    }
}

void Database::addUser(const User& user) {
    auto users = loadUsers();
    users.push_back(user);
    saveUsers(users);
}

// Exam Operations
std::vector<Exam> Database::loadExams() {
    std::vector<Exam> exams;
    std::ifstream file(examsFile);
    if (!file.is_open()) return exams;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto tokens = Serialization::split(line, '|');
        if (tokens.size() >= 9 && tokens[0] == "EXAM") {
            Exam exam;
            exam.examId = Serialization::unescape(tokens[1]);
            exam.title = Serialization::unescape(tokens[2]);
            exam.durationMinutes = std::stoi(tokens[3]);
            exam.startTime = static_cast<std::time_t>(std::stoll(tokens[4]));
            exam.endTime = static_cast<std::time_t>(std::stoll(tokens[5]));
            exam.noBacktrack = (std::stoi(tokens[6]) == 1);
            exam.randomizeQuestions = (std::stoi(tokens[7]) == 1);
            int questionCount = std::stoi(tokens[8]);

            for (int i = 0; i < questionCount; ++i) {
                if (!std::getline(file, line)) break;
                auto qTokens = Serialization::split(line, '|');
                if (qTokens.size() >= 4 && qTokens[0] == "QUESTION") {
                    Question q;
                    q.questionText = Serialization::unescape(qTokens[1]);
                    q.correctOptionIndex = std::stoi(qTokens[2]);
                    int optionCount = std::stoi(qTokens[3]);
                    for (int o = 0; o < optionCount && o + 4 < static_cast<int>(qTokens.size()); ++o) {
                        q.options.push_back(Serialization::unescape(qTokens[o + 4]));
                    }
                    exam.questions.push_back(q);
                }
            }
            exams.push_back(exam);
        }
    }
    return exams;
}

void Database::saveExams(const std::vector<Exam>& exams) {
    std::ofstream file(examsFile);
    if (!file.is_open()) return;

    for (const auto& exam : exams) {
        file << "EXAM|"
             << Serialization::escape(exam.examId) << "|"
             << Serialization::escape(exam.title) << "|"
             << exam.durationMinutes << "|"
             << static_cast<long long>(exam.startTime) << "|"
             << static_cast<long long>(exam.endTime) << "|"
             << (exam.noBacktrack ? 1 : 0) << "|"
             << (exam.randomizeQuestions ? 1 : 0) << "|"
             << exam.questions.size() << "\n";

        for (const auto& q : exam.questions) {
            file << "QUESTION|"
                 << Serialization::escape(q.questionText) << "|"
                 << q.correctOptionIndex << "|"
                 << q.options.size();
            for (const auto& opt : q.options) {
                file << "|" << Serialization::escape(opt);
            }
            file << "\n";
        }
    }
}

void Database::addExam(const Exam& exam) {
    auto exams = loadExams();
    exams.push_back(exam);
    saveExams(exams);
}

// Result Operations
std::vector<Result> Database::loadResults() {
    std::vector<Result> results;
    std::ifstream file(resultsFile);
    if (!file.is_open()) return results;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto tokens = Serialization::split(line, '|');
        if (tokens.size() >= 9) {
            Result result;
            result.username = Serialization::unescape(tokens[0]);
            result.examId = Serialization::unescape(tokens[1]);
            result.examTitle = Serialization::unescape(tokens[2]);
            result.percentage = std::stod(tokens[3]);
            result.correctAnswers = std::stoi(tokens[4]);
            result.totalQuestions = std::stoi(tokens[5]);
            result.timestamp = static_cast<std::time_t>(std::stoll(tokens[6]));
            result.focusLossCount = std::stoi(tokens[7]);
            result.cheatingStatus = Serialization::unescape(tokens[8]);
            results.push_back(result);
        }
    }
    return results;
}

void Database::saveResults(const std::vector<Result>& results) {
    std::ofstream file(resultsFile);
    if (!file.is_open()) return;

    for (const auto& res : results) {
        file << Serialization::escape(res.username) << "|"
             << Serialization::escape(res.examId) << "|"
             << Serialization::escape(res.examTitle) << "|"
             << res.percentage << "|"
             << res.correctAnswers << "|"
             << res.totalQuestions << "|"
             << static_cast<long long>(res.timestamp) << "|"
             << res.focusLossCount << "|"
             << Serialization::escape(res.cheatingStatus) << "\n";
    }
}

void Database::addResult(const Result& result) {
    auto results = loadResults();
    results.push_back(result);
    saveResults(results);
}

// Feedback Operations
std::vector<Feedback> Database::loadFeedback() {
    std::vector<Feedback> feedbackList;
    std::ifstream file(feedbackFile);
    if (!file.is_open()) return feedbackList;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        auto tokens = Serialization::split(line, '|');
        if (tokens.size() >= 4) {
            Feedback fb;
            fb.username = Serialization::unescape(tokens[0]);
            fb.rating = std::stoi(tokens[1]);
            fb.comments = Serialization::unescape(tokens[2]);
            fb.timestamp = static_cast<std::time_t>(std::stoll(tokens[3]));
            feedbackList.push_back(fb);
        }
    }
    return feedbackList;
}

void Database::saveFeedback(const std::vector<Feedback>& feedbackList) {
    std::ofstream file(feedbackFile);
    if (!file.is_open()) return;

    for (const auto& fb : feedbackList) {
        file << Serialization::escape(fb.username) << "|"
             << fb.rating << "|"
             << Serialization::escape(fb.comments) << "|"
             << static_cast<long long>(fb.timestamp) << "\n";
    }
}

void Database::addFeedback(const Feedback& feedback) {
    auto feedbackList = loadFeedback();
    feedbackList.push_back(feedback);
    saveFeedback(feedbackList);
}
