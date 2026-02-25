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

int Order::getOrderId() const {
    return orderId;
}

std::string Order::getUsername() const {
    return username;
}

int Order::getUserScore() const {
    return userScore;
}

double Order::getTotalPrice() const {
    return totalPrice;
}

std::string Order::getDestinationCity() const {
    return destinationCity;
}

std::time_t Order::getOrderTime() const {
    return orderTime;
}

std::time_t Order::getDeliveryTime() const {
    return deliveryTime;
}

OrderStatus Order::getStatus() const {
    return status;
}

void Order::setStatus(OrderStatus newStatus) {
    status = newStatus;
    if (newStatus == ORDER_DELIVERED) {
        deliveryTime = std::time(nullptr);
    }
}

void Order::markAsDelivered() {
    status = ORDER_DELIVERED;
    deliveryTime = std::time(nullptr);
}

void Order::markAsCancelled() {
    status = ORDER_CANCELLED;
}

bool Order::operator<(const Order& other) const {
    if (userScore != other.userScore) {
        return userScore < other.userScore; 
    }
    return orderTime > other.orderTime; 
}

bool Order::operator>(const Order& other) const {
    if (userScore != other.userScore) {
        return userScore > other.userScore;
    }
    return orderTime < other.orderTime;
}

bool Order::operator==(const Order& other) const {
    return orderId == other.orderId;
}