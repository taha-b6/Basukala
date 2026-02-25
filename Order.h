#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include <memory>
#include <ctime>

enum OrderStatus {
    ORDER_PENDING,
    ORDER_PROCESSING,
    ORDER_DELIVERED,
    ORDER_CANCELLED
};

class Order {
private:
    static int nextOrderId;
    
    int orderId;
    std::string username;
    int userScore; 
    double totalPrice;
    std::string destinationCity;
    std::time_t orderTime;
    std::time_t deliveryTime;
    OrderStatus status;
    
public:
    Order(const std::string& username, int userScore, double totalPrice, const std::string& destinationCity);
    
    int getOrderId() const;
    std::string getUsername() const;
    int getUserScore() const;
    double getTotalPrice() const;
    std::string getDestinationCity() const;
    std::time_t getOrderTime() const;
    std::time_t getDeliveryTime() const;
    OrderStatus getStatus() const;
    
    void setStatus(OrderStatus newStatus);
    void markAsDelivered();
    void markAsCancelled();

    bool operator<(const Order& other) const;  
    bool operator>(const Order& other) const;  
    bool operator==(const Order& other) const;
    
    void displayOrderInfo() const;
    void displayDeliveryInfo() const;
    void displaySummary() const;

    double getWaitingTimeInHours() const;

    std::string toString() const;
    std::string toFileString() const;

    static std::shared_ptr<Order> fromFileString(const std::string& data);
};

#endif