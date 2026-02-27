#ifndef USERMANAGER_H
#define USERMANAGER_H

#include "HashTable.h"
#include "User.h"
#include <string>
#include <vector>
#include <memory>

class UserManager {
private:
    HashTable<std::string, std::shared_ptr<User>> userTable;
    std::shared_ptr<User> currentUser;
    
    const std::string ADMIN_USERNAME = "admin";
    const std::string ADMIN_PASSWORD = "admin123";
    bool adminLoggedIn;
    
    size_t hashPassword(const std::string& password) const;
    
public:
    UserManager();
    ~UserManager();
    
    bool registerUser(const std::string& username, const std::string& password, double initialBalance = 0.0);
    
    bool loginUser(const std::string& username, const std::string& password);
    bool loginAdmin(const std::string& username, const std::string& password);
    void logout();

    bool userExists(const std::string& username) const;
    std::shared_ptr<User> getUser(const std::string& username) const;
    std::vector<std::shared_ptr<User>> getAllUsers() const;
    bool deleteUser(const std::string& username);
    
    std::shared_ptr<User> getCurrentUser() const;
    bool isAdminLoggedIn() const;
    int getUserCount() const;

    void displayAllUsers() const;
    void displayCurrentUserInfo() const;

    bool authenticateUser(const std::string& username, const std::string& password) const;
    void updateUserScore(const std::string& username, int points) ;

    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif