#ifndef ORDERMANAGER_H
#define ORDERMANAGER_H

#include <vector>
#include <memory>
#include <string>
#include "Order.h"
#include "Product.h"
#include "User.h"
#include "OrderQueue.h"
#include <algorithm>
#include <map>


class OrderManager {
private:
    OrderQueue orderQueue;
    std::vector<std::shared_ptr<Order>> completedOrders;
    
    
    int totalOrdersProcessed;
    double totalRevenue;
    
    bool validateOrder(const std::shared_ptr<Order>& order) const;
    
public:
    OrderManager();

    bool processOrder(const std::shared_ptr<Order>& order);
    bool processNextOrder();
    void processAllOrders();

    bool processPayment(const std::shared_ptr<User>& user, const std::shared_ptr<Order>& order);
    bool refundPayment(const std::shared_ptr<User>& user, const std::shared_ptr<Order>& order);

    bool finalizeOrder(const std::shared_ptr<Order>& order);
    bool cancelOrder(int orderId);

    std::shared_ptr<Order> getOrderById(int orderId) const;
    std::vector<std::shared_ptr<Order>> getOrdersByUser(const std::string& username) const;
    std::vector<std::shared_ptr<Order>> getOrdersByStatus(OrderStatus status) const;
    std::vector<std::shared_ptr<Order>> getPendingOrders() const;
    std::vector<std::shared_ptr<Order>> getCompletedOrders() const;
    
    void displayOrderStatistics() const;
    void displayCompletedOrders() const;
    void displayUserOrderHistory(const std::string& username) const;
    
    double getTotalRevenue() const;
    int getTotalOrdersCount() const;
    int getPendingOrdersCount() const;
    
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    
    void clearCompletedOrders();
};

#endif