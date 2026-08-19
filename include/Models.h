#ifndef MODELS_H
#define MODELS_H

#include <string>
#include <vector>
#include <ctime>

// Role enumeration
enum class UserRole {
    ADMIN,
    STUDENT
};

inline std::string roleToString(UserRole role) {
    return (role == UserRole::ADMIN) ? "Admin" : "Student";
}

inline UserRole stringToRole(const std::string& roleStr) {
    return (roleStr == "Admin") ? UserRole::ADMIN : UserRole::STUDENT;
}

// User Model
struct User {
    std::string username;
    std::string passwordHash; // Simple obfuscation/hash for resume demonstration
    UserRole role;
    std::string fullName;
};

// Question Model
struct Question {
    std::string questionText;
    std::vector<std::string> options; // Typically 4 options
    int correctOptionIndex; // 0 to 3
};

// Exam Model
struct Exam {
    std::string examId;
    std::string title;
    int durationMinutes;
    std::time_t startTime; // Scheduled window start
    std::time_t endTime;   // Scheduled window end
    std::vector<Question> questions;
    bool noBacktrack;       // Student cannot return to previous questions
    bool randomizeQuestions; // Shuffles questions for each student
};

// Result Model
struct Result {
    std::string username;
    std::string examId;
    std::string examTitle;
    double percentage;
    int correctAnswers;
    int totalQuestions;
    std::time_t timestamp;
    int focusLossCount;
    std::string cheatingStatus; // "Passed-Clean", "Flagged-Suspicious", "Disqualified-Cheated"
};

// Feedback Model
struct Feedback {
    std::string username;
    int rating; // 1 to 5 stars
    std::string comments;
    std::time_t timestamp;
};

// Helper utilities for serializing text data safely with delimiters
namespace Serialization {
    inline std::string escape(const std::string& str) {
        std::string res;
        for (char c : str) {
            if (c == '|') res += "\\p"; // escape pipe
            else if (c == '\n') res += "\\n"; // escape newline
            else if (c == '\\') res += "\\\\"; // escape backslash
            else res += c;
        }
        return res;
    }

    inline std::string unescape(const std::string& str) {
        std::string res;
        for (size_t i = 0; i < str.length(); ++i) {
            if (str[i] == '\\' && i + 1 < str.length()) {
                char next = str[i + 1];
                if (next == 'p') res += '|';
                else if (next == 'n') res += '\n';
                else if (next == '\\') res += '\\';
                else { res += '\\'; res += next; }
                i++;
            } else {
                res += str[i];
            }
        }
        return res;
    }

    // Split utility
    inline std::vector<std::string> split(const std::string& str, char delimiter) {
        std::vector<std::string> tokens;
        std::string token;
        bool inEscape = false;
        for (char c : str) {
            if (inEscape) {
                token += c;
                inEscape = false;
            } else if (c == '\\') {
                token += c;
                inEscape = true;
            } else if (c == delimiter) {
                tokens.push_back(token);
                token.clear();
            } else {
                token += c;
            }
        }
        tokens.push_back(token);
        return tokens;
    }
}

#endif // MODELS_H
