#include "AuthManager.h"
#include <sstream>
#include <iomanip>
#include <algorithm>

AuthManager::AuthManager(Database& database) : db(database), currentUser(nullptr) {}

std::string AuthManager::hashPassword(const std::string& password) {
    // DJB2 Hash algorithm combined with simple hex formatting for secure storage simulation
    unsigned long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c;
    }
    std::stringstream ss;
    ss << std::hex << std::setw(16) << std::setfill('0') << hash;
    return ss.str();
}

void AuthManager::initializeDefaultAdmin() {
    auto users = db.loadUsers();
    bool hasAdmin = false;
    for (const auto& u : users) {
        if (u.role == UserRole::ADMIN) {
            hasAdmin = true;
            break;
        }
    }

    if (!hasAdmin) {
        User defaultAdmin;
        defaultAdmin.username = "admin";
        defaultAdmin.passwordHash = hashPassword("admin123");
        defaultAdmin.role = UserRole::ADMIN;
        defaultAdmin.fullName = "System Administrator";
        db.addUser(defaultAdmin);
    }
}

bool AuthManager::registerStudent(const std::string& username, const std::string& password, const std::string& fullName) {
    auto users = db.loadUsers();
    
    // Check if user already exists
    for (const auto& u : users) {
        if (u.username == username) {
            return false;
        }
    }

    User student;
    student.username = username;
    student.passwordHash = hashPassword(password);
    student.role = UserRole::STUDENT;
    student.fullName = fullName;

    db.addUser(student);
    return true;
}

bool AuthManager::registerAdmin(const std::string& username, const std::string& password, const std::string& fullName) {
    auto users = db.loadUsers();
    
    // Check if user already exists
    for (const auto& u : users) {
        if (u.username == username) {
            return false;
        }
    }

    User admin;
    admin.username = username;
    admin.passwordHash = hashPassword(password);
    admin.role = UserRole::ADMIN;
    admin.fullName = fullName;

    db.addUser(admin);
    return true;
}

bool AuthManager::login(const std::string& username, const std::string& password) {
    auto users = db.loadUsers();
    std::string hashedInput = hashPassword(password);

    for (const auto& u : users) {
        if (u.username == username && u.passwordHash == hashedInput) {
            currentUser = std::make_shared<User>(u);
            return true;
        }
    }
    return false;
}

void AuthManager::logout() {
    currentUser = nullptr;
}

bool AuthManager::isLoggedIn() const {
    return currentUser != nullptr;
}

std::shared_ptr<User> AuthManager::getCurrentUser() const {
    return currentUser;
}

bool AuthManager::isAdmin() const {
    return isLoggedIn() && currentUser->role == UserRole::ADMIN;
}

bool AuthManager::isStudent() const {
    return isLoggedIn() && currentUser->role == UserRole::STUDENT;
}

std::vector<User> AuthManager::getAllStudents() {
    std::vector<User> students;
    auto users = db.loadUsers();
    for (const auto& u : users) {
        if (u.role == UserRole::STUDENT) {
            students.push_back(u);
        }
    }
    return students;
}
