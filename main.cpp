#include <iostream>
#include <memory>
#include <vector>
#include <string>
#include <limits>
#include <cstdlib>

#include "UserManager.h"
#include "ProductManager.hpp"
#include "DeliveryManager.hpp"
#include "OrderManager.h"
#include "Product.hpp"
#include "Order.h"

void displayMainMenu();
void handleUserRegistration(UserManager &userMgr);
void handleUserLogin(UserManager &userMgr, ProductManager &productMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr);
void handleAdminLogin(UserManager &userMgr, ProductManager &productMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr);
void userMenu(std::shared_ptr<User> user, ProductManager &productMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr, UserManager &userMgr);
void adminMenu(ProductManager &productMgr, UserManager &userMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr);
void shoppingPage(std::shared_ptr<User> user, ProductManager &productMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr, UserManager &userMgr);
void clearScreen();
void pause();

int main()
{
    UserManager userMgr;
    ProductManager productMgr;
    DeliveryManager deliveryMgr;
    OrderManager orderMgr;

    userMgr.loadFromFile("users.dat");

    deliveryMgr.setupMap();

    productMgr.addProduct(1, "Laptop", 999.99, 10, "Digital");
    productMgr.addProduct(2, "Smartphone", 499.99, 20, "Digital");
    productMgr.addProduct(3, "T-Shirt", 19.99, 50, "Clothing");
    productMgr.addProduct(4, "Jeans", 49.99, 30, "Clothing");
    productMgr.addProduct(5, "Shampoo", 12.99, 100, "Beauty");
    productMgr.addProduct(6, "Lipstick", 9.99, 200, "Beauty");
    productMgr.addProduct(7, "Rice", 29.99, 500, "Market");
    productMgr.addProduct(8, "Milk", 1.99, 1000, "Market");
    productMgr.addProduct(9, "C++ Book", 39.99, 15, "Book");
    productMgr.addProduct(10, "Novel", 14.99, 25, "Book");

    int choice;
    do
    {
        displayMainMenu();
        std::cin >> choice;
        switch (choice)
        {
        case 1:
            handleUserRegistration(userMgr);
            break;
        case 2:
            handleUserLogin(userMgr, productMgr, orderMgr, deliveryMgr);
            break;
        case 3:
            handleAdminLogin(userMgr, productMgr, orderMgr, deliveryMgr);
            break;
        case 4:
            std::cout << "Exiting... Goodbye!\n";
            break;
        default:
            std::cout << "Invalid choice. Try again.\n";
            pause();
        }
    } while (choice != 4);

    userMgr.saveToFile("users.dat");

    return 0;
}

void displayMainMenu()
{
    clearScreen();
    std::cout << "========================================\n";
    std::cout << "        BASUKALA SHOP SYSTEM\n";
    std::cout << "========================================\n";
    std::cout << "1. Register New User\n";
    std::cout << "2. User Login\n";
    std::cout << "3. Admin Login\n";
    std::cout << "4. Exit\n";
    std::cout << "Enter choice: ";
}

void handleUserRegistration(UserManager &userMgr)
{
    clearScreen();
    std::cout << "--- User Registration ---\n";
    std::string username, password;
    double balance;
    std::cout << "Username: ";
    std::cin >> username;
    std::cout << "Password (min 6 chars): ";
    std::cin >> password;
    std::cout << "Initial balance: ";
    std::cin >> balance;
    if (userMgr.registerUser(username, password, balance))
    {
        userMgr.saveToFile("users.dat");
    }
    pause();
}

void handleUserLogin(UserManager &userMgr, ProductManager &productMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr)
{
    clearScreen();
    std::cout << "--- User Login ---\n";
    std::string username, password;
    std::cout << "Username: ";
    std::cin >> username;
    std::cout << "Password: ";
    std::cin >> password;
    if (userMgr.loginUser(username, password))
    {
        auto user = userMgr.getCurrentUser();
        userMenu(user, productMgr, orderMgr, deliveryMgr, userMgr);
        userMgr.logout();
    }
    else
    {
        pause();
    }
}

void handleAdminLogin(UserManager &userMgr, ProductManager &productMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr)
{
    clearScreen();
    std::cout << "--- Admin Login ---\n";
    std::string username, password;
    std::cout << "Username: ";
    std::cin >> username;
    std::cout << "Password: ";
    std::cin >> password;
    if (userMgr.loginAdmin(username, password))
    {
        adminMenu(productMgr, userMgr, orderMgr, deliveryMgr);
        userMgr.logout();
    }
    else
    {
        pause();
    }
}

void userMenu(std::shared_ptr<User> user, ProductManager &productMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr, UserManager &userMgr)
{
    int choice;
    do
    {
        clearScreen();
        std::cout << "========================================\n";
        std::cout << "          USER MENU - " << user->getUsername() << "\n";
        std::cout << "========================================\n";
        user->displayInfo();
        std::cout << "1. Go Shopping\n";
        std::cout << "2. View Order History\n";
        std::cout << "3. Increase Balance\n";
        std::cout << "4. Logout\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;
        switch (choice)
        {
        case 1:
        {
            shoppingPage(user, productMgr, orderMgr, deliveryMgr, userMgr);
            break;
        }
        case 2:
        {
            clearScreen();
            user->displayOrderHistory();
            pause();
            break;
        }
        case 3:
        {
            double amount;
            std::cout << "Enter amount to add: ";
            std::cin >> amount;
            if (user->increaseBalance(amount))
            {
                std::cout << "Balance updated.\n";
                userMgr.saveToFile("users.dat");
            }
            else
            {
                std::cout << "Invalid amount.\n";
            }
            pause();
            break;
        }
        case 4:
        {
            std::cout << "Logging out...\n";
            break;
        }
        default:
        {
            std::cout << "Invalid choice.\n";
            pause();
        }
        }
    } while (choice != 4);
}

void adminMenu(ProductManager &productMgr, UserManager &userMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr)
{
    int choice;
    do
    {
        clearScreen();
        std::cout << "========================================\n";
        std::cout << "            ADMIN MENU\n";
        std::cout << "========================================\n";
        std::cout << "1. Add Product\n";
        std::cout << "2. Remove Product\n";
        std::cout << "3. View All Users\n";
        std::cout << "4. Process Next Order\n";
        std::cout << "5. Process All Orders\n";
        std::cout << "6. View Delivery Queue\n";
        std::cout << "7. View Order Statistics\n";
        std::cout << "8. Find Shortest Path (Test Map)\n";
        std::cout << "9. Logout\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;
        switch (choice)
        {
        case 1:
        {
            int id;
            std::string name, category;
            double price;
            int stock;
            std::cout << "Enter product ID: ";
            std::cin >> id;
            std::cout << "Enter product name: ";
            std::cin.ignore();
            std::getline(std::cin, name);
            std::cout << "Enter price: ";
            std::cin >> price;
            std::cout << "Enter stock: ";
            std::cin >> stock;
            std::cout << "Enter category (Digital, Clothing, Beauty, Market, Book): ";
            std::cin >> category;
            productMgr.addProduct(id, name, price, stock, category);
            pause();
            break;
        }
        case 2:
        {
            std::string name, category;
            std::cout << "Enter product name to remove: ";
            std::cin.ignore();
            std::getline(std::cin, name);
            std::cout << "Enter category: ";
            std::cin >> category;
            productMgr.removeProduct(name, category);
            pause();
            break;
        }
        case 3:
            clearScreen();
            userMgr.displayAllUsers();
            pause();
            break;
        case 4:
        {
            clearScreen();
            orderMgr.processNextOrder();
            pause();
            break;
        }
        case 5:
        {
            clearScreen();
            orderMgr.processAllOrders();
            pause();
            break;
        }
        case 6:
        {
            clearScreen();
            orderMgr.displayPendingOrders();
            orderMgr.displayOrderStatistics();
            pause();
            break;
        }
        case 7:
        {
            clearScreen();
            orderMgr.displayOrderStatistics();
            pause();
            break;
        }
        case 8:
        {
            std::string start, end;
            std::cout << "Available cities: Bimsy, Garoua, Debrecen, Lae, Merribell, Wimble, Aguascalientes, Froli, Tainan, Honiara, Twinklehollow, Trinkleby\n";
            std::cout << "Enter start city: ";
            std::cin >> start;
            std::cout << "Enter end city: ";
            std::cin >> end;
            deliveryMgr.findShortestPath(start, end);
            pause();
            break;
        }
        case 9:
        {
            std::cout << "Logging out...\n";
            break;
        }
        default:
        {
            std::cout << "Invalid choice.\n";
            pause();
        }
        }
    } while (choice != 9);
}

void shoppingPage(std::shared_ptr<User> user, ProductManager &productMgr, OrderManager &orderMgr, DeliveryManager &deliveryMgr, UserManager &userMgr)
{
    std::vector<Product *> cart;
    int choice;
    do
    {
        clearScreen();
        std::cout << "========================================\n";
        std::cout << "           SHOPPING PAGE\n";
        std::cout << "========================================\n";
        std::cout << "User: " << user->getUsername() << " | Balance: $" << user->getBalance() << "\n";
        std::cout << "Items in cart: " << cart.size() << "\n";
        std::cout << "1. Browse Categories\n";
        std::cout << "2. Search Product (autocomplete)\n";
        std::cout << "3. View Cart\n";
        std::cout << "4. Checkout\n";
        std::cout << "5. Back to User Menu\n";
        std::cout << "Enter choice: ";
        std::cin >> choice;

        switch (choice)
        {
        case 1:
        {
            std::cout << "Categories: Digital, Clothing, Beauty, Market, Book\n";
            std::string cat;
            std::cout << "Enter category: ";
            std::cin >> cat;
            productMgr.showCategory(cat);
            std::string prodName;
            std::cout << "Enter product name to add to cart (or 0 to cancel): ";
            std::cin.ignore();
            std::getline(std::cin, prodName);
            if (prodName != "0")
            {
                Product *prod = productMgr.findProductByName(prodName);
                if (prod)
                {
                    cart.push_back(prod);
                    std::cout << "Added " << prodName << " to cart.\n";
                }
                else
                {
                    std::cout << "Product not found.\n";
                }
            }
            pause();
            break;
        }
        case 2:
        {
            std::string query;
            std::cout << "Enter product name prefix: ";
            std::cin.ignore();
            std::getline(std::cin, query);
            auto suggestions = productMgr.getSearchSuggestions(query);
            if (suggestions.empty())
            {
                std::cout << "No suggestions.\n";
            }
            else
            {
                std::cout << "Suggestions:\n";
                for (const auto &s : suggestions)
                {
                    std::cout << " - " << s << "\n";
                }
            }
            pause();
            break;
        }
        case 3:
        {
            clearScreen();
            std::cout << "Cart contains:\n";
            if (cart.empty())
                std::cout << "Empty\n";
            else
            {
                for (size_t i = 0; i < cart.size(); ++i)
                {
                    std::cout << i + 1 << ". " << cart[i]->getName() << " $" << cart[i]->getPrice() << "\n";
                }
            }
            pause();
            break;
        }
        case 4:
        {
            if (cart.empty())
            {
                std::cout << "Cart is empty.\n";
                pause();
                break;
            }
            double total = 0;
            for (auto p : cart)
                total += p->getPrice();
            if (!user->canAfford(total))
            {
                std::cout << "Insufficient balance. Need $" << total << "\n";
                pause();
                break;
            }
            std::cout << "Available cities: Bimsy, Garoua, Debrecen, Lae, Merribell, Wimble, Aguascalientes, Froli, Tainan, Honiara, Twinklehollow, Trinkleby\n";
            std::string dest;
            std::cout << "Enter destination city: ";
            std::cin >> dest;

            user->decreaseBalance(total);
            std::cout << "Purchase successful! Total paid: $" << total << "\n";

            userMgr.saveToFile("users.dat");

            cart.clear();
            pause();
            break;
        }
        case 5:
        {
            break;
        }
        default:
        {
            std::cout << "Invalid choice.\n";
            pause();
        }
        }
    } while (choice != 5);
}

void clearScreen()
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause()
{
    std::cout << "\nPress Enter to continue...";
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::cin.get();
}
