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