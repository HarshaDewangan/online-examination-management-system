#include "UIHelper.h"
#include "Database.h"
#include "AuthManager.h"
#include "ExamManager.h"
#include "Models.h"

#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <ctime>
#include <fstream>

// Helper to parse date-time string "YYYY-MM-DD HH:MM" into time_t
std::time_t parseDateTime(const std::string& str) {
    int year, month, day, hour, minute;
#ifdef _MSC_VER
    if (sscanf_s(str.c_str(), "%d-%d-%d %d:%d", &year, &month, &day, &hour, &minute) != 5) {
        return 0;
    }
#else
    if (sscanf(str.c_str(), "%d-%d-%d %d:%d", &year, &month, &day, &hour, &minute) != 5) {
        return 0;
    }
#endif

    std::tm tm = {};
    tm.tm_year = year - 1900;
    tm.tm_mon = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min = minute;
    tm.tm_sec = 0;
    tm.tm_isdst = -1;

    return std::mktime(&tm);
}

// Seeder to create sample exams for demonstration
void seedSampleData(Database& db) {
    auto exams = db.loadExams();
    if (exams.empty()) {
        Exam sampleExam;
        sampleExam.examId = "cpp-basics-101";
        sampleExam.title = "C++ Core Fundamentals Mock Exam";
        sampleExam.durationMinutes = 5;
        
        // Window active from 1 hour ago until 48 hours from now
        std::time_t now = std::time(nullptr);
        sampleExam.startTime = now - 3600;
        sampleExam.endTime = now + 172800;
        
        sampleExam.noBacktrack = true;
        sampleExam.randomizeQuestions = true;

        Question q1;
        q1.questionText = "Which of the following is the correct syntax to output text to the console in C++?";
        q1.options = {
            "print(\"Hello World\");",
            "System.out.println(\"Hello World\");",
            "std::cout << \"Hello World\";",
            "Console.WriteLine(\"Hello World\");"
        };
        q1.correctOptionIndex = 2; // C

        Question q2;
        q2.questionText = "Which C++ STL container stores elements in a contiguous block of memory and allows fast random access?";
        q2.options = {
            "std::list",
            "std::vector",
            "std::set",
            "std::map"
        };
        q2.correctOptionIndex = 1; // B

        Question q3;
        q3.questionText = "How do you define a multiline comment in C++?";
        q3.options = {
            "// Comment line 1 \\n // Comment line 2",
            "/* Comment line 1 \\n    Comment line 2 */",
            "# Comment line 1 \\n # Comment line 2",
            "<!-- Comment line 1 \\n      Comment line 2 -->"
        };
        q3.correctOptionIndex = 1; // B

        Question q4;
        q4.questionText = "What does the 'std::' prefix represent in C++?";
        q4.options = {
            "Standard namespace identifier",
            "Standard library database symbol",
            "Static data wrapper directive",
            "System terminal output device"
        };
        q4.correctOptionIndex = 0; // A

        Question q5;
        q5.questionText = "Which keyword is used to allocate memory dynamically on the heap in C++?";
        q5.options = {
            "malloc",
            "alloc",
            "new",
            "create"
        };
        q5.correctOptionIndex = 2; // C

        sampleExam.questions = {q1, q2, q3, q4, q5};
        db.addExam(sampleExam);
    }
}

// Function Declarations for Menu Routing
void runMainMenu(AuthManager& auth, ExamManager& examMgr, Database& db);
void runAdminPanel(AuthManager& auth, ExamManager& examMgr, Database& db);
void runStudentPanel(AuthManager& auth, ExamManager& examMgr, Database& db);

// Main Orchestrator
int main() {
    UI::initConsole();
    Database db("data");
    AuthManager auth(db);
    ExamManager examMgr(db);

    // Bootstrap default admin and mock questions
    auth.initializeDefaultAdmin();
    seedSampleData(db);

    runMainMenu(auth, examMgr, db);

    UI::clearScreen();
    std::cout << UI::CYAN << "Thank you for using Online Examination Portal. Goodbye!" << UI::RESET << std::endl;
    return 0;
}

void runMainMenu(AuthManager& auth, ExamManager& examMgr, Database& db) {
    while (true) {
        UI::printHeader("Main Portal Entry");
        UI::drawMenu("AUTHENTICATION MODULE", {
            "Login to Account",
            "Register Student Account",
            "Help Desk / Security Manual",
            "Exit Portal"
        });

        int choice = UI::getIntegerInput("Enter choice: ", 1, 4);

        if (choice == 1) { // Login
            UI::printHeader("Secure Portal Login");
            std::cout << "Enter credentials to access your terminal.\n\n";
            std::string username = UI::getRequiredStringInput("Username: ");
            std::string password = UI::getPasswordInput("Password: ");

            UI::printLoadingBar("Authenticating session keys", 800);

            if (auth.login(username, password)) {
                if (auth.isAdmin()) {
                    runAdminPanel(auth, examMgr, db);
                } else {
                    runStudentPanel(auth, examMgr, db);
                }
            } else {
                std::cout << UI::RED << "Error: Invalid username or password!" << UI::RESET << std::endl;
                UI::showPressEnterToContinue();
            }
        } 
        else if (choice == 2) { // Register
            UI::printHeader("Student Account Registration");
            std::cout << "Create student credentials for examination entry.\n\n";
            std::string fullName = UI::getRequiredStringInput("Full Name: ");
            std::string username = UI::getRequiredStringInput("Username: ");
            std::string password = UI::getPasswordInput("Password: ");

            if (auth.registerStudent(username, password, fullName)) {
                std::cout << UI::GREEN << "\nSuccess: Registration complete! You can now log in." << UI::RESET << std::endl;
            } else {
                std::cout << UI::RED << "\nError: Username already exists! Please try another username." << UI::RESET << std::endl;
            }
            UI::showPressEnterToContinue();
        } 
        else if (choice == 3) { // Help
            UI::printHeader("Help Desk & Security Policies");
            std::vector<std::string> info = {
                "PORTAL SECURITY POLICIES & ANTI-CHEAT MANUAL:",
                "",
                "1. Window Lockdown: Active focus inspection keeps track of student activity.",
                "   Alt-Tabbing or switching applications registers a Focus Loss warning.",
                "   Exceeding 3 warnings results in instant exam termination & grading of 0.00%.",
                "",
                "2. Scheduling Window: Exams can only be loaded and taken inside the scheduled",
                "   time boundaries set by the Admin. Date/time checks are strictly verified.",
                "",
                "3. Randomization Engine: Questions are randomly ordered, and answer options",
                "   are dynamically shuffled for every unique student session.",
                "",
                "4. Feedback Channel: Students are encouraged to submit exam portal feedback.",
                "",
                "Admin Default Credentials: admin / admin123"
            };
            UI::drawBox("HELP & MANUAL", info, UI::MAGENTA);
            UI::showPressEnterToContinue();
        } 
        else if (choice == 4) { // Exit
            break;
        }
    }
}

void runAdminPanel(AuthManager& auth, ExamManager& examMgr, Database& db) {
    while (true) {
        UI::printHeader("Administrator Command Center");
        std::cout << "Current Operator: " << UI::BOLD << auth.getCurrentUser()->fullName << UI::RESET << "\n\n";
        
        UI::drawMenu("ADMIN CONTROL BOARD", {
            "Create New Examination",
            "View All Examinations",
            "Delete Examination",
            "View Student Exam Results",
            "Check Detailed Cheating / Proctoring Logs",
            "Review Students Feedback",
            "Logout Session"
        });

        int choice = UI::getIntegerInput("Enter choice: ", 1, 7);

        if (choice == 1) { // Create Exam
            UI::printHeader("Setup New Examination");
            Exam exam;
            exam.examId = UI::getRequiredStringInput("Enter Unique Exam ID (e.g. math-101): ");
            
            // Check uniqueness
            auto exams = examMgr.getAllExams();
            bool duplicate = false;
            for (const auto& e : exams) {
                if (e.examId == exam.examId) {
                    duplicate = true;
                    break;
                }
            }
            if (duplicate) {
                std::cout << UI::RED << "Error: Exam ID already exists!" << UI::RESET << std::endl;
                UI::showPressEnterToContinue();
                continue;
            }

            exam.title = UI::getRequiredStringInput("Enter Exam Title: ");
            exam.durationMinutes = UI::getIntegerInput("Enter Exam Duration (minutes): ", 1, 300);
            
            std::cout << "\nSet Schedule Windows (Format: YYYY-MM-DD HH:MM)\n";
            while (true) {
                std::string startStr = UI::getRequiredStringInput("Start Date/Time: ");
                exam.startTime = parseDateTime(startStr);
                if (exam.startTime != 0) break;
                std::cout << UI::RED << "Invalid date format. Please try again." << UI::RESET << "\n";
            }
            while (true) {
                std::string endStr = UI::getRequiredStringInput("End Date/Time: ");
                exam.endTime = parseDateTime(endStr);
                if (exam.endTime != 0) {
                    if (exam.endTime > exam.startTime) break;
                    std::cout << UI::RED << "End time must be after start time." << UI::RESET << "\n";
                } else {
                    std::cout << UI::RED << "Invalid date format. Please try again." << UI::RESET << "\n";
                }
            }

            exam.noBacktrack = UI::getConfirmInput("Enable strict 'No Backtrack' mode (students cannot change previous answers)?");
            exam.randomizeQuestions = UI::getConfirmInput("Enable 'Randomize Questions & Shuffled Options' mode?");

            int qCount = UI::getIntegerInput("\nEnter number of questions: ", 1, 100);
            for (int i = 0; i < qCount; ++i) {
                std::cout << UI::CYAN << "\n--- Question " << (i + 1) << " ---" << UI::RESET << "\n";
                Question q;
                q.questionText = UI::getRequiredStringInput("Enter Question text: ");
                
                std::cout << "Enter 4 options:\n";
                q.options.resize(4);
                q.options[0] = UI::getRequiredStringInput("  Option A: ");
                q.options[1] = UI::getRequiredStringInput("  Option B: ");
                q.options[2] = UI::getRequiredStringInput("  Option C: ");
                q.options[3] = UI::getRequiredStringInput("  Option D: ");

                int correctIndex = UI::getIntegerInput("Enter correct option index (1=A, 2=B, 3=C, 4=D): ", 1, 4);
                q.correctOptionIndex = correctIndex - 1;

                exam.questions.push_back(q);
            }

            examMgr.createExam(exam);
            std::cout << UI::GREEN << "\nSuccess: Examination created successfully!" << UI::RESET << std::endl;
            UI::showPressEnterToContinue();
        }
        else if (choice == 2) { // View Exams
            UI::printHeader("All Examinations Database");
            auto exams = examMgr.getAllExams();
            if (exams.empty()) {
                std::cout << "No exams configured in the system." << std::endl;
            } else {
                for (const auto& e : exams) {
                    std::vector<std::string> details = {
                        "Exam ID:    " + e.examId,
                        "Duration:   " + std::to_string(e.durationMinutes) + " mins",
                        "Questions:  " + std::to_string(e.questions.size()),
                        "Start Date: " + UI::formatTime(e.startTime),
                        "End Date:   " + UI::formatTime(e.endTime),
                        "Lockdown:   " + std::string(e.noBacktrack ? "No Backtrack" : "Standard") + 
                                       ", " + (e.randomizeQuestions ? "Randomized" : "Fixed")
                    };
                    UI::drawBox(e.title, details, UI::CYAN);
                }
            }
            UI::showPressEnterToContinue();
        }
        else if (choice == 3) { // Delete Exam
            UI::printHeader("Remove Examination");
            std::string examId = UI::getRequiredStringInput("Enter Exam ID to delete: ");
            if (examMgr.deleteExam(examId)) {
                std::cout << UI::GREEN << "\nSuccess: Exam deleted successfully!" << UI::RESET << std::endl;
            } else {
                std::cout << UI::RED << "\nError: Exam ID not found." << UI::RESET << std::endl;
            }
            UI::showPressEnterToContinue();
        }
        else if (choice == 4) { // View Results
            UI::printHeader("Student Examination Performance Ledger");
            auto results = examMgr.getAllResults();
            if (results.empty()) {
                std::cout << "No student grades recorded yet." << std::endl;
            } else {
                for (const auto& r : results) {
                    std::string statusColor = UI::GREEN;
                    if (r.cheatingStatus == "Disqualified-Cheated") statusColor = UI::RED;
                    else if (r.cheatingStatus == "Flagged-Suspicious") statusColor = UI::YELLOW;

                    std::vector<std::string> details = {
                        "Student:   " + r.username,
                        "Score:     " + std::to_string(r.correctAnswers) + " / " + std::to_string(r.totalQuestions) + 
                                      " (" + std::to_string(r.percentage) + "%)",
                        "Status:    " + r.cheatingStatus,
                        "Warnings:  " + std::to_string(r.focusLossCount),
                        "Taken At:  " + UI::formatTime(r.timestamp)
                    };
                    UI::drawBox(r.examTitle + " (" + r.examId + ")", details, statusColor);
                }
            }
            UI::showPressEnterToContinue();
        }
        else if (choice == 5) { // Check Cheating Logs
            UI::printHeader("Security Monitor: Detailed Cheating Logs");
            std::ifstream file("data/cheating_logs.txt");
            if (!file.is_open() || file.peek() == std::ifstream::traits_type::eof()) {
                std::cout << "No cheating violations or focus losses have been logged." << std::endl;
            } else {
                std::string line;
                while (std::getline(file, line)) {
                    std::cout << line << "\n";
                }
            }
            UI::showPressEnterToContinue();
        }
        else if (choice == 6) { // Feedback list
            UI::printHeader("System Feedback & User Ratings");
            auto feed = db.loadFeedback();
            if (feed.empty()) {
                std::cout << "No user feedback submitted yet." << std::endl;
            } else {
                for (const auto& f : feed) {
                    std::string ratingStars(f.rating, '*');
                    std::vector<std::string> details = {
                        "User:    " + f.username,
                        "Rating:  " + ratingStars + " (" + std::to_string(f.rating) + "/5 stars)",
                        "Date:    " + UI::formatTime(f.timestamp),
                        "Comments: " + f.comments
                    };
                    UI::drawBox("FEEDBACK ENTRY", details, UI::MAGENTA);
                }
            }
            UI::showPressEnterToContinue();
        }
        else if (choice == 7) { // Logout
            auth.logout();
            break;
        }
    }
}

void runStudentPanel(AuthManager& auth, ExamManager& examMgr, Database& db) {
    while (true) {
        UI::printHeader("Student Access Console");
        std::cout << "Welcome, " << UI::BOLD << auth.getCurrentUser()->fullName << UI::RESET << "\n\n";

        UI::drawMenu("STUDENT CONTROL PANEL", {
            "Take Scheduled Examination",
            "View Grade History & Results",
            "Give Portal Feedback",
            "Access Student Help & Guidelines",
            "Logout Session"
        });

        int choice = UI::getIntegerInput("Enter choice: ", 1, 5);
        std::string username = auth.getCurrentUser()->username;

        if (choice == 1) { // Take Exam
            UI::printHeader("Scheduled Examinations Board");
            auto available = examMgr.getAvailableExamsForStudent(username);
            if (available.empty()) {
                std::cout << "No new exams scheduled or available for you at this time." << std::endl;
                UI::showPressEnterToContinue();
            } else {
                std::cout << "Select an exam below to begin. Focus monitoring will be active.\n\n";
                std::vector<std::string> options;
                for (const auto& e : available) {
                    options.push_back(e.title + " (" + e.examId + ") - " + std::to_string(e.durationMinutes) + " mins");
                }
                options.push_back("Return to Student Panel");
                UI::drawMenu("AVAILABLE EXAMS", options);
                
                int optChoice = UI::getIntegerInput("Choose exam: ", 1, static_cast<int>(options.size()));
                if (optChoice <= static_cast<int>(available.size())) {
                    std::string examId = available[optChoice - 1].examId;
                    examMgr.runExam(examId, username);
                }
            }
        }
        else if (choice == 2) { // View History
            UI::printHeader("Your Academic Grade Book");
            auto results = examMgr.getStudentResults(username);
            if (results.empty()) {
                std::cout << "You have not taken any exams on this portal yet." << std::endl;
            } else {
                for (const auto& r : results) {
                    std::string statusColor = UI::GREEN;
                    if (r.cheatingStatus == "Disqualified-Cheated") statusColor = UI::RED;
                    else if (r.cheatingStatus == "Flagged-Suspicious") statusColor = UI::YELLOW;

                    std::vector<std::string> details = {
                        "Score:    " + std::to_string(r.correctAnswers) + " / " + std::to_string(r.totalQuestions) +
                                      " (" + std::to_string(r.percentage) + "%)",
                        "Warnings: " + std::to_string(r.focusLossCount),
                        "Date:     " + UI::formatTime(r.timestamp),
                        "Status:   " + r.cheatingStatus
                    };
                    UI::drawBox(r.examTitle + " (" + r.examId + ")", details, statusColor);
                }
            }
            UI::showPressEnterToContinue();
        }
        else if (choice == 3) { // Feedback
            UI::printHeader("Portal Feedback Registry");
            std::cout << "Help us improve this testing platform. Your feedback is visible to administrators.\n\n";
            int rating = UI::getIntegerInput("Rate the platform interface (1 to 5 stars): ", 1, 5);
            std::string comments = UI::getRequiredStringInput("Enter comments: ");

            Feedback fb;
            fb.username = username;
            fb.rating = rating;
            fb.comments = comments;
            fb.timestamp = std::time(nullptr);

            db.addFeedback(fb);
            std::cout << UI::GREEN << "\nSuccess: Thank you! Feedback recorded." << UI::RESET << std::endl;
            UI::showPressEnterToContinue();
        }
        else if (choice == 4) { // Help
            UI::printHeader("Student Examination Guidelines");
            std::vector<std::string> lines = {
                "HOW TO TAKE AN EXAM ON THIS PORTAL:",
                "",
                "1. Choose 'Take Scheduled Examination' from the menu.",
                "2. Read the rules and hit Enter to immediately start.",
                "3. Standard timer displays. Key in options: A, B, C, or D.",
                "4. STRICT LOCKDOWN: Do NOT click outside the terminal or open",
                "   other applications. If you do, it will count as a focus loss.",
                "   3 focus losses will instantly disqualify you (0% score).",
                "5. View your grades immediately upon exam completion.",
                "",
                "Technical issues? Contact your institution proctor desk."
            };
            UI::drawBox("GUIDELINES", lines, UI::BLUE);
            UI::showPressEnterToContinue();
        }
        else if (choice == 5) { // Logout
            auth.logout();
            break;
        }
    }
}
