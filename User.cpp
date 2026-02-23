#include "User.h"
#include <iostream>
#include <iomanip>
#include <algorithm>

size_t User::hashPassword(const std::string& password) const {
    return std::hash<std::string>{}(password);
}

User::User() : balance(0.0), score(0), userType(USER_REGULAR), hashedPassword(0) {}

User::User(const std::string& username, const std::string& password, 
           double initialBalance, int initialScore, UserType type)
    : username(username), balance(initialBalance), 
      score(initialScore), userType(type) {
    
    hashedPassword = hashPassword(password);
    
    if (initialBalance < 0) {
        std::cerr << "⚠️ Warning: Negative initial balance for user: " << username << "\n";
        balance = 0.0;
    }
    if (initialScore < 0) {
        std::cerr << "⚠️ Warning: Negative initial score for user: " << username << "\n";
        score = 0;
    }
}

std::string User::getUsername() const {
    return username;
}

size_t User::getHashedPassword() const {
    return hashedPassword;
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

void User::setBalance(double newBalance) {
    if (newBalance >= 0) {
        balance = newBalance;
    } else {
        std::cerr << "❌ Error: Balance cannot be negative!\n";
    }
}

void User::setScore(int newScore) {
    if (newScore >= 0) {
        score = newScore;
    } else {
        std::cerr << "❌ Error: Score cannot be negative!\n";
    }
}

void User::setPassword(const std::string& newPassword) {
    hashedPassword = hashPassword(newPassword);
}

bool User::increaseBalance(double amount) {
    if (amount > 0) {
        balance += amount;
        return true;
    }
    std::cout << "❌ Error: Amount must be positive!\n";
    return false;
}

bool User::decreaseBalance(double amount) {
    if (amount > 0 && balance >= amount) {
        balance -= amount;
        return true;
    }
    if (amount <= 0) {
        std::cerr << "❌ Error: Amount must be positive!\n";
    } else {
        std::cerr << "❌ Error: Insufficient balance!\n";
    }
    return false;
}

bool User::canAfford(double amount) const {
    return balance >= amount && amount > 0;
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
    return hashedPassword == hashPassword(pwd);
}
