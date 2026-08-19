#ifndef DATABASE_H
#define DATABASE_H

#include "Models.h"
#include <vector>
#include <string>

class Database {
private:
    std::string dataDir;
    std::string usersFile;
    std::string examsFile;
    std::string resultsFile;
    std::string feedbackFile;

    void ensureDirectoryExists();

public:
    Database(const std::string& directory = "data");

    // User Operations
    std::vector<User> loadUsers();
    void saveUsers(const std::vector<User>& users);
    void addUser(const User& user);

    // Exam Operations
    std::vector<Exam> loadExams();
    void saveExams(const std::vector<Exam>& exams);
    void addExam(const Exam& exam);

    // Result Operations
    std::vector<Result> loadResults();
    void saveResults(const std::vector<Result>& results);
    void addResult(const Result& result);

    // Feedback Operations
    std::vector<Feedback> loadFeedback();
    void saveFeedback(const std::vector<Feedback>& feedbackList);
    void addFeedback(const Feedback& feedback);
};

#endif // DATABASE_H
