#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include <functional> // برای std::hash

class Order;

enum UserType {
    USER_REGULAR,
    USER_ADMIN
};

class User {
private:
    std::string username;
    size_t hashedPassword;
    double balance;
    int score;
    UserType userType;

    size_t hashPassword(const std::string& password) const;

public:
    User();
    User(const std::string& username, const std::string& password, double initialBalance = 0.0, int initialScore = 0, UserType type = USER_REGULAR);

    std::string getUsername() const;
    size_t getHashedPassword() const; 
    double getBalance() const;
    int getScore() const;
    UserType getUserType() const;
    
    void setBalance(double newBalance);
    void setScore(int newScore);
    void setPassword(const std::string& newPassword); 
    
    bool increaseBalance(double amount);
    bool decreaseBalance(double amount);
    bool canAfford(double amount) const;

    void increaseScore(int points);
    void decreaseScore(int points);
    
    bool checkPassword(const std::string& pwd) const; 

};

#endif