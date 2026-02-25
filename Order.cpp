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

void Order::displayOrderInfo() const {
    std::cout << "========================================\n";
    std::cout << "            ORDER #" << orderId << "\n";
    std::cout << "========================================\n";
    std::cout << "👤 Customer: " << username << "\n";
    std::cout << "⭐ Customer Score: " << userScore << "\n";
    std::cout << "📍 Destination: " << destinationCity << "\n";
    std::cout << "💰 Total Price: $" << std::fixed << std::setprecision(2) << totalPrice << "\n";
    
    std::string statusStr;
    switch (status) {
        case ORDER_PENDING: 
            statusStr = "⏳ PENDING"; 
            break;
        case ORDER_PROCESSING: 
            statusStr = "🔄 PROCESSING"; 
            break;
        case ORDER_DELIVERED: 
            statusStr = "✅ DELIVERED"; 
            break;
        case ORDER_CANCELLED: 
            statusStr = "❌ CANCELLED"; 
            break;
    }
    std::cout << "📦 Status: " << statusStr << "\n";
    
    std::cout << "----------------------------------------\n";
}

void Order::displayDeliveryInfo() const {
    std::cout << "🚚 DELIVERY INFO - Order #" << orderId << "\n";
    std::cout << "👤 Customer: " << username << " (Score: " << userScore << ")\n";
    std::cout << "📍 Destination: " << destinationCity << "\n";
    std::cout << "💰 Total: $" << std::fixed << std::setprecision(2) << totalPrice << "\n";
}

void Order::displaySummary() const {

    std::cout << "#" << orderId << " | " << username << " | Score: " << userScore << " | To: " << destinationCity << " | $" << std::fixed << std::setprecision(2) << totalPrice << "\n";
}

double Order::getWaitingTimeInHours() const {
    if (deliveryTime == 0) return 0.0;
    double seconds = difftime(deliveryTime, orderTime);
    return seconds / 3600.0; 
}

std::string Order::toString() const {
    std::ostringstream oss;
    oss << "Order{id=" << orderId << ", user=" << username << ", score=" << userScore << ", destination=" << destinationCity << ", price=" << totalPrice;
    return oss.str();
}

std::string Order::toFileString() const {
    std::ostringstream oss;
    oss << orderId << "|" << username << "|" << userScore << "|" << totalPrice << "|" << destinationCity << "|" << orderTime << "|" << deliveryTime << "|" << status << "|";
    
    return oss.str();
}

std::shared_ptr<Order> Order::fromFileString(const std::string& data) {
    // hanoz niaz be camel codan darad vali baraye shoro nullptr return mikonad
    return nullptr;
}