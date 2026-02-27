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
    
public:
    UserManager();
    ~UserManager();
};

#endif