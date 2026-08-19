#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H

#include "Database.h"
#include "Models.h"
#include <memory>

class AuthManager {
private:
    Database& db;
    std::shared_ptr<User> currentUser;

    std::string hashPassword(const std::string& password);

public:
    AuthManager(Database& database);

    // Initial check to make sure at least one Admin exists
    void initializeDefaultAdmin();

    // Authentication operations
    bool registerStudent(const std::string& username, const std::string& password, const std::string& fullName);
    bool registerAdmin(const std::string& username, const std::string& password, const std::string& fullName);
    bool login(const std::string& username, const std::string& password);
    void logout();

    // Session accessors
    bool isLoggedIn() const;
    std::shared_ptr<User> getCurrentUser() const;
    bool isAdmin() const;
    bool isStudent() const;

    // Admin management tools
    std::vector<User> getAllStudents();
};

#endif // AUTHMANAGER_H
