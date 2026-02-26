#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <memory>

class Order;

enum UserType {
    USER_REGULAR,
    USER_ADMIN
};

class User {
private:
    std::string username;
    std::string password;
    double balance;
    int score;
    UserType userType;
    std::vector<std::shared_ptr<Order>> orderHistory;

public:
    User();
    User(const std::string& username, const std::string& password, double initialBalance = 0.0, int initialScore = 0, UserType type = USER_REGULAR);

    std::string getUsername() const;
    std::string getPassword() const;
    double getBalance() const;
    int getScore() const;
    UserType getUserType() const;
    const std::vector<std::shared_ptr<Order>>& getOrderHistory() const;
    size_t getOrderCount() const;
    
    void setBalance(double newBalance);
    void setScore(int newScore);
    void setPassword(const std::string& newPassword); 
    
    bool increaseBalance(double amount);
    bool decreaseBalance(double amount);
    bool canAfford(double amount) const;

    void addOrderToHistory(const std::shared_ptr<Order>& order);
    void clearOrderHistory();

    void increaseScore(int points);
    void decreaseScore(int points);
    
    bool checkPassword(const std::string& pwd) const; 

    void displayInfo() const;
    void displayOrderHistory() const;
    void displaySummary() const;

    bool operator==(const User& other) const;
    bool operator!=(const User& other) const;
    bool operator<(const User& other) const;
};

#endif