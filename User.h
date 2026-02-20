#ifndef USER_H
#define USER_H

#include <string>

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

public:
    User();

    std::string getUsername() const;
    double getBalance() const;
    int getScore() const;
    UserType getUserType() const;

};

#endif