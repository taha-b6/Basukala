#include "UserManager.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <functional>

UserManager::UserManager() : adminLoggedIn(false) {}

UserManager::~UserManager() {}

size_t UserManager::hashPassword(const std::string& password) const {
    return std::hash<std::string>{}(password);
}

bool UserManager::registerUser(const std::string& username, const std::string& password, double initialBalance) {
    if (username.empty()) {
        std::cout << "Username cannot be empty!\n";
        return false;
    }
    
    if (password.empty()) {
        std::cout << "Password cannot be empty!\n";
        return false;
    }
    
    if (password.length() < 6) {
        std::cout << "Password must be at least 6 characters!\n";
        return false;
    }
    
    if (initialBalance < 0) {
        std::cout << "Initial balance cannot be negative!\n";
        return false;
    }
    
    if (userExists(username)) {
        std::cout << "Username '" << username << "' already exists!\n";
        return false;
    }
    
    auto newUser = std::make_shared<User>(username, password, initialBalance, 0, USER_REGULAR);
    userTable.insert(username, newUser);
    
    std::cout << "User '" << username << "' registered successfully!\n";
    std::cout << "Initial balance: $" << std::fixed << std::setprecision(2) << initialBalance << "\n";
    return true;
}

bool UserManager::loginUser(const std::string& username, const std::string& password) {
    auto user = getUser(username);
    
    if (!user) {
        std::cout << "User '" << username << "' does not exist!\n";
        return false;
    }
    
    if (!user->checkPassword(password)) {
        std::cout << "Incorrect password!\n";
        return false;
    }
    
    currentUser = user;
    adminLoggedIn = false;
    
    std::cout << "Welcome back, " << username << "!\n";
    user->displaySummary();
    
    return true;
}

bool UserManager::loginAdmin(const std::string& username, const std::string& password) {
    if (username == ADMIN_USERNAME && password == ADMIN_PASSWORD) {
        adminLoggedIn = true;
        currentUser = nullptr;
        std::cout << "Admin logged in successfully!\n";
        return true;
    }
    
    std::cout << "Invalid admin credentials!\n";
    return false;
}

void UserManager::logout() {
    if (adminLoggedIn) {
        std::cout << "Admin logged out.\n";
        adminLoggedIn = false;
    } 
    else if (currentUser) {
        std::cout << "Goodbye, " << currentUser->getUsername() << "!\n";
        currentUser = nullptr;
    }
}

bool UserManager::userExists(const std::string& username) const {
    return userTable.contains(username);
}

std::shared_ptr<User> UserManager::getUser(const std::string& username) const {
    auto userPtr = userTable.get(username);
    if (userPtr) {
        return *userPtr;
    }
    return nullptr;
}

std::vector<std::shared_ptr<User>> UserManager::getAllUsers() const {
    std::vector<std::shared_ptr<User>> users;
    auto userPtrs = userTable.getValues();
    
    for (const auto& userPtr : userPtrs) {
        users.push_back(userPtr);
    }
    
    return users;
}

bool UserManager::deleteUser(const std::string& username) {
    if (currentUser && currentUser->getUsername() == username) {
        std::cout << "Cannot delete currently logged in user!\n";
        return false;
    }
    
    if (userTable.remove(username)) {
        std::cout << "User '" << username << "' deleted successfully.\n";
        return true;
    }
    
    std::cout << "User '" << username << "' not found!\n";
    return false;
}

std::shared_ptr<User> UserManager::getCurrentUser() const {
    return currentUser;
}

bool UserManager::isAdminLoggedIn() const {
    return adminLoggedIn;
}

int UserManager::getUserCount() const {
    return userTable.size();
}

void UserManager::displayAllUsers() const {
    auto users = getAllUsers();
    
    if (users.empty()) {
        std::cout << "No users registered.\n";
        return;
    }
    
    std::cout << "\n========================================\n";
    std::cout << "       ALL REGISTERED USERS (" << users.size() << ")\n";
    std::cout << "========================================\n";
    
    std::cout << std::left << std::setw(20) << "USERNAME" << std::setw(15) << "BALANCE" << std::setw(10) << "SCORE" << std::setw(10) << "ORDERS" << std::setw(12) << "TYPE" << "\n";
    std::cout << std::string(67, '-') << "\n";
    
    for (const auto& user : users) {
        if (user) {
            std::cout << std::left << std::setw(20) << user->getUsername() << std::setw(15) << std::fixed << std::setprecision(2) << ("$" + std::to_string(user->getBalance())) << std::setw(10) << user->getScore() << std::setw(10) << user->getOrderCount() << std::setw(12) << (user->getUserType() == USER_ADMIN ? "ADMIN" : "REGULAR") << "\n";
        }
    }
    
    userTable.displayStats();
}

void UserManager::displayCurrentUserInfo() const {
    if (currentUser) {
        currentUser->displayInfo();
    } 
    else if (adminLoggedIn) {
        std::cout << "Admin is currently logged in.\n";
    } 
    else {
        std::cout << "No user logged in.\n";
    }
}