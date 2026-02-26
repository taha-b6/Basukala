#include "User.h"
#include "Order.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

User::User() : balance(0.0), score(0), userType(USER_REGULAR) {}

User::User(const std::string& username, const std::string& password, double initialBalance, int initialScore, UserType type) : username(username), password(password), balance(initialBalance), score(initialScore), userType(type) {
    
    if (initialBalance < 0) {
        std::cerr << "Warning: Negative initial balance for user: " << username << "\n";
        balance = 0.0;
    }
    if (initialScore < 0) {
        std::cerr << "Warning: Negative initial score for user: " << username << "\n";
        score = 0;
    }
}

std::string User::getUsername() const {
    return username;
}

std::string User::getPassword() const {
    return password;
}

double User::getBalance() const {
    return balance;
}

int User::getScore() const {
    return score;
}

UserType User::getUserType() const {
    return userType;
}

const std::vector<std::shared_ptr<Order>>& User::getOrderHistory() const {
    return orderHistory;
}

size_t User::getOrderCount() const {
    return orderHistory.size();
}

void User::setBalance(double newBalance) {
    if (newBalance >= 0) {
        balance = newBalance;
    } else {
        std::cerr << "Error: Balance cannot be negative!\n";
    }
}

void User::setScore(int newScore) {
    if (newScore >= 0) {
        score = newScore;
    } else {
        std::cerr << "Error: Score cannot be negative!\n";
    }
}

void User::setPassword(const std::string& newPassword) {
    password = newPassword;
}

bool User::increaseBalance(double amount) {
    if (amount > 0) {
        balance += amount;
        return true;
    }
    std::cout << "Error: Amount must be positive!\n";
    return false;
}

bool User::decreaseBalance(double amount) {
    if (amount > 0 && balance >= amount) {
        balance -= amount;
        return true;
    }
    if (amount <= 0) {
        std::cerr << "Error: Amount must be positive!\n";
    } else {
        std::cerr << "Error: Insufficient balance!\n";
    }
    return false;
}

bool User::canAfford(double amount) const {
    return balance >= amount && amount > 0;
}

void User::addOrderToHistory(const std::shared_ptr<Order>& order) {
    if (order) {
        orderHistory.push_back(order);
    } else {
        std::cerr << "Error: Cannot add null order to history!\n";
    }
}

void User::clearOrderHistory() {
    orderHistory.clear();
}

void User::increaseScore(int points) {
    if (points > 0) {
        score += points;
    }
}

void User::decreaseScore(int points) {
    if (points > 0) {
        score = std::max(0, score - points);
    }
}

bool User::checkPassword(const std::string& pwd) const {
    return password == pwd;
}

void User::displayInfo() const {
    std::cout << "========================================\n";
    std::cout << "            USER INFORMATION\n";
    std::cout << "========================================\n";
    std::cout << "👤 Username: " << username << "\n";
    std::cout << "💰 Balance: $" << std::fixed << std::setprecision(2) << balance << "\n";
    std::cout << "⭐ Score: " << score << "\n";
    std::cout << "📦 Total Orders: " << orderHistory.size() << "\n";
    std::cout << "🔰 User Type: " << (userType == USER_ADMIN ? "ADMIN" : "REGULAR") << "\n";
    std::cout << "----------------------------------------\n";
}

void User::displayOrderHistory() const {
    if (orderHistory.empty()) {
        std::cout << "📭 No orders in history.\n";
        return;
    }
    
    std::cout << "========================================\n";
    std::cout << "          ORDER HISTORY (" << orderHistory.size() << " orders)\n";
    std::cout << "========================================\n";
    
    double totalSpent = 0.0;
    for (size_t i = 0; i < orderHistory.size(); ++i) {
        std::cout << "\n📋 Order #" << (i + 1) << ":\n";
        if (orderHistory[i]) {
            orderHistory[i]->displayOrderInfo();
            totalSpent += orderHistory[i]->getTotalPrice();
        } else {
            std::cout << "   (Order details unavailable)\n";
        }
    }
    
    std::cout << "\n----------------------------------------\n";
    std::cout << "💰 Total Spent: $" << std::fixed << std::setprecision(2) << totalSpent << "\n";
}

void User::displaySummary() const {
    std::cout << username << " | Balance: $" << balance << " | Score: " << score << " | Orders: " << orderHistory.size() << "\n";
}

bool User::operator==(const User& other) const {
    return username == other.username;
}

bool User::operator!=(const User& other) const {
    return !(*this == other);
}

bool User::operator<(const User& other) const {
    return username < other.username;
}