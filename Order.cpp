#include "Order.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <chrono>

int Order::nextOrderId = 1000;

Order::Order(const std::string& username, int userScore, double totalPrice, const std::string& destinationCity)
    : username(username), userScore(userScore), totalPrice(totalPrice), destinationCity(destinationCity), status(ORDER_PENDING) {
    
    orderId = nextOrderId++;
    orderTime = std::time(nullptr);
    deliveryTime = 0;
}