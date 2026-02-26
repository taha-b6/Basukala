#include "OrderManager.h"
#include <iostream>
#include <iomanip>
#include <map>
#include <fstream>

OrderManager::OrderManager() : totalOrdersProcessed(0), totalRevenue(0.0) {}

bool OrderManager::validateOrder(const std::shared_ptr<Order>& order) const {
    if (!order) {
        std::cerr << "Error: Null order!\n";
        return false;
    }
    
    if (order->getProducts().empty()) {
        std::cerr << "Error: Order has no products!\n";
        return false;
    }
    
    if (order->getTotalPrice() <= 0) {
        std::cerr << "Error: Invalid total price!\n";
        return false;
    }
    
    if (order->getDestinationCity().empty()) {
        std::cerr << "Error: No destination city!\n";
        return false;
    }
    
    return true;
}

bool OrderManager::processOrder(const std::shared_ptr<Order>& order) {
    if (!validateOrder(order)) {
        return false;
    }
    
    std::cout << "\nProcessing Order #" << order->getOrderId() << "...\n";
    
    if (!checkProductAvailability(order->getProducts())) {
        std::cout << "Some products are out of stock!\n";
        return false;
    }
    
    if (!deductInventory(order)) {
        std::cout << "Failed to deduct inventory!\n";
        return false;
    }
    
    for (const auto& product : order->getProducts()) {
        if (product) {
            product->incrementSoldCount();
        }
    }
    
    order->markAsDelivered();
    completedOrders.push_back(order);
    
    totalOrdersProcessed++;
    totalRevenue += order->getTotalPrice();
    
    std::cout << "Order #" << order->getOrderId() << " processed successfully!\n";
    std::cout << "Revenue: $" << std::fixed << std::setprecision(2) << order->getTotalPrice() << "\n";
    
    return true;
}

bool OrderManager::processNextOrder() {
    if (orderQueue.isEmpty()) {
        std::cout << "No pending orders to process.\n";
        return false;
    }
    
    auto nextOrder = orderQueue.peek();
    std::cout << "\nNext order in queue:\n";
    nextOrder->displaySummary();
    
    char confirm;
    std::cout << "Process this order? (y/n): ";
    std::cin >> confirm;
    
    if (confirm == 'y' || confirm == 'Y') {
        auto order = orderQueue.dequeue();
        return processOrder(order);
    }
    
    std::cout << "Order processing skipped.\n";
    return false;
}

void OrderManager::processAllOrders() {
    if (orderQueue.isEmpty()) {
        std::cout << "No pending orders to process.\n";
        return;
    }
    
    int initialCount = orderQueue.size();
    int successCount = 0;
    
    std::cout << "\n========================================\n";
    std::cout << "   PROCESSING ALL ORDERS (" << initialCount << ")\n";
    std::cout << "========================================\n";
    
    while (!orderQueue.isEmpty()) {
        auto order = orderQueue.dequeue();
        if (processOrder(order)) {
            successCount++;
        } 
        else {
            orderQueue.enqueue(order);
        }
        std::cout << "---\n";
    }
    
    std::cout << "\nProcessing complete!\n";
    std::cout << "Successful: " << successCount << "/" << initialCount << "\n";
    std::cout << "Total Revenue: $" << std::fixed << std::setprecision(2) << totalRevenue << "\n";
}

bool OrderManager::processPayment(const std::shared_ptr<User>& user, const std::shared_ptr<Order>& order) {
    if (!user || !order) {
        return false;
    }
    
    double amount = order->getTotalPrice();
    
    if (user->canAfford(amount)) {
        if (user->decreaseBalance(amount)) {
            std::cout << "Payment of $" << std::fixed << std::setprecision(2) << amount << " processed successfully.\n";
            return true;
        }
    }
    
    std::cout << "Payment failed: Insufficient balance!\n";
    return false;
}

bool OrderManager::refundPayment(const std::shared_ptr<User>& user, const std::shared_ptr<Order>& order) {
    if (!user || !order) {
        return false;
    }
    
    user->increaseBalance(order->getTotalPrice());
    std::cout << "Refund of $" << std::fixed << std::setprecision(2) << order->getTotalPrice() << " issued to " << user->getUsername() << "\n";
    return true;
}

bool OrderManager::finalizeOrder(const std::shared_ptr<Order>& order) {
    if (!order) {
        return false;
    }
    
    orderQueue.enqueue(order);
    
    std::cout << "Order #" << order->getOrderId() << " finalized and added to delivery queue.\n";
    std::cout << "Priority Score: " << order->getUserScore() << "\n";
    
    return true;
}

bool OrderManager::cancelOrder(int orderId) {
    if (orderQueue.cancelOrder(orderId)) {
        std::cout << "Order #" << orderId << " cancelled successfully.\n";
        return true;
    }
    
    for (auto it = completedOrders.begin(); it != completedOrders.end(); ++it) {
        if ((*it)->getOrderId() == orderId) {
            (*it)->markAsCancelled();
            
            restoreInventory(*it);
            
            completedOrders.erase(it);
            std::cout << "Order #" << orderId << " cancelled and removed from completed orders.\n";
            return true;
        }
    }
    
    std::cout << "Order #" << orderId << " not found.\n";
    return false;
}

std::shared_ptr<Order> OrderManager::getOrderById(int orderId) const {
    auto order = orderQueue.findOrder(orderId);
    if (order) {
        return order;
    }
    
    for (const auto& o : completedOrders) {
        if (o->getOrderId() == orderId) {
            return o;
        }
    }
    
    return nullptr;
}

std::vector<std::shared_ptr<Order>> OrderManager::getOrdersByUser(const std::string& username) const {
    std::vector<std::shared_ptr<Order>> userOrders;
    
    auto queueOrders = orderQueue.getOrdersByUser(username);
    userOrders.insert(userOrders.end(), queueOrders.begin(), queueOrders.end());
    
    for (const auto& order : completedOrders) {
        if (order->getUsername() == username) {
            userOrders.push_back(order);
        }
    }
    
    std::sort(userOrders.begin(), userOrders.end(), [](const std::shared_ptr<Order>& a, const std::shared_ptr<Order>& b) {
            return a->getOrderTime() > b->getOrderTime();
        });
    
    return userOrders;
}

std::vector<std::shared_ptr<Order>> OrderManager::getOrdersByStatus(OrderStatus status) const {
    std::vector<std::shared_ptr<Order>> statusOrders;
    
    if (status == ORDER_PENDING) {
        return getPendingOrders();
    }
    
    for (const auto& order : completedOrders) {
        if (order->getStatus() == status) {
            statusOrders.push_back(order);
        }
    }
    
    return statusOrders;
}

std::vector<std::shared_ptr<Order>> OrderManager::getPendingOrders() const {
    std::vector<std::shared_ptr<Order>> pending;
    
    auto queueOrders = orderQueue.getOrdersByStatus(ORDER_PENDING);
    pending.insert(pending.end(), queueOrders.begin(), queueOrders.end());
    
    return pending;
}

std::vector<std::shared_ptr<Order>> OrderManager::getCompletedOrders() const {
    return completedOrders;
}

void OrderManager::displayOrderStatistics() const {
    std::cout << "\n========================================\n";
    std::cout << "         ORDER SYSTEM STATISTICS\n";
    std::cout << "========================================\n";
    
    std::cout << "Overall Statistics:\n";
    std::cout << "Total Orders Processed: " << totalOrdersProcessed << "\n";
    std::cout << "Total Revenue: $" << std::fixed << std::setprecision(2) << totalRevenue << "\n";
    std::cout << "Average Order Value: $" << (totalOrdersProcessed > 0 ? totalRevenue / totalOrdersProcessed : 0) << "\n\n";
    
    std::cout << "Queue Status:\n";
    orderQueue.displayQueueStats();
    
    std::cout << "\nCompleted Orders: " << completedOrders.size() << "\n";
    
    if (!completedOrders.empty()) {
        double completedRevenue = 0.0;
        for (const auto& order : completedOrders) {
            completedRevenue += order->getTotalPrice();
        }
        std::cout << "Completed Revenue: $" << std::fixed << std::setprecision(2) << completedRevenue << "\n";
    }
}

void OrderManager::displayCompletedOrders() const {
    if (completedOrders.empty()) {
        std::cout << "No completed orders.\n";
        return;
    }
    
    std::cout << "\n========================================\n";
    std::cout << "       COMPLETED ORDERS (" << completedOrders.size() << ")\n";
    std::cout << "========================================\n";
    
    for (const auto& order : completedOrders) {
        order->displaySummary();
    }
}

void OrderManager::displayUserOrderHistory(const std::string& username) const {
    auto orders = getOrdersByUser(username);
    
    if (orders.empty()) {
        std::cout << "No orders found for user '" << username << "'.\n";
        return;
    }
    
    std::cout << "\n========================================\n";
    std::cout << "   ORDER HISTORY - " << username << " (" << orders.size() << " orders)\n";
    std::cout << "========================================\n";
    
    double totalSpent = 0.0;
    for (const auto& order : orders) {
        order->displaySummary();
        totalSpent += order->getTotalPrice();
    }
    
    std::cout << "\nTotal Spent: $" << std::fixed << std::setprecision(2) << totalSpent << "\n";
}

double OrderManager::getTotalRevenue() const {
    return totalRevenue;
}

int OrderManager::getTotalOrdersCount() const {
    return totalOrdersProcessed;
}

int OrderManager::getPendingOrdersCount() const {
    return orderQueue.size();
}

void OrderManager::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file for writing: " << filename << "\n";
        return;
    }
    
    file << totalOrdersProcessed << "\n";
    file << totalRevenue << "\n";
    file << completedOrders.size() << "\n";
    
    for (const auto& order : completedOrders) {
        file << order->toFileString() << "\n";
    }
    
    file.close();
    orderQueue.saveToFile(filename);
    
    std::cout << "Order manager data saved to " << filename << "\n";
}

void OrderManager::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Error: Cannot open file for reading: " << filename << "\n";
        return;
    }
    
    file >> totalOrdersProcessed;
    file >> totalRevenue;
    
    int completedCount;
    file >> completedCount;
    
    for (int i = 0; i < completedCount; ++i) {
        std::string line;
        file.ignore();
        std::getline(file, line);
        auto order = Order::fromFileString(line);
        if (order) {
            completedOrders.push_back(order);
        }
    }
    
    file.close();
    orderQueue.loadFromFile(filename);
    
    std::cout << "Order manager data loaded from " << filename << "\n";
}

void OrderManager::clearCompletedOrders() {
    completedOrders.clear();
    std::cout << "Completed orders cleared.\n";
}