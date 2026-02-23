#include "User.h"
#include <iostream>
#include <iomanip>
#include <algorithm>


User::User() : balance(0.0), score(0), userType(USER_REGULAR), hashedPassword(0) {}

std::string User::getUsername() const {
    return username;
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

