#ifndef EXAMMANAGER_H
#define EXAMMANAGER_H

#include "Database.h"
#include "Models.h"
#include "AntiCheating.h"
#include <string>
#include <vector>

class ExamManager {
private:
    Database& db;
    AntiCheating antiCheat;

public:
    ExamManager(Database& database);

    // Admin Operations
    void createExam(const Exam& exam);
    std::vector<Exam> getAllExams();
    bool deleteExam(const std::string& examId);
    std::vector<Result> getAllResults();

    // Student Operations
    std::vector<Exam> getAvailableExamsForStudent(const std::string& username);
    std::vector<Result> getStudentResults(const std::string& username);
    
    // Core Exam Flow
    void runExam(const std::string& examId, const std::string& username);
    
    // Date/Time helper
    bool isExamActive(const Exam& exam);
};

#endif // EXAMMANAGER_H
