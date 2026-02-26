#ifndef ORDERQUEUE_H
#define ORDERQUEUE_H

#include <vector>
#include <memory>
#include <string>
#include "Order.h"

class OrderQueue {
private:
    struct HeapNode {
        std::shared_ptr<Order> order;
        int insertionOrder; 
        
        HeapNode(std::shared_ptr<Order> o, int insertOrder) : order(o), insertionOrder(insertOrder) {}
        
        bool operator<(const HeapNode& other) const {
            if (order->getUserScore() != other.order->getUserScore()) {
                return order->getUserScore() < other.order->getUserScore();
            }
            return insertionOrder > other.insertionOrder;
        }
    };
    
    std::vector<HeapNode> heap;
    int nextInsertionOrder; 
    int totalProcessed;
    
    void heapifyUp(int index);
    void heapifyDown(int index);
    int parent(int index) const;
    int leftChild(int index) const;
    int rightChild(int index) const;
    
public:
    OrderQueue();
    
    void enqueue(const std::shared_ptr<Order>& order);
    std::shared_ptr<Order> dequeue();
    std::shared_ptr<Order> peek() const;
    
    bool isEmpty() const;
    int size() const;
    int getPendingCount() const;
    int getTotalProcessed() const;
    void clear();
    
    bool contains(int orderId) const;
    std::shared_ptr<Order> findOrder(int orderId) const;
    std::vector<std::shared_ptr<Order>> getOrdersByUser(const std::string& username) const;
    std::vector<std::shared_ptr<Order>> getOrdersByDestination(const std::string& city) const;

    void displayAllOrders() const;
    void displayPendingOrders() const;
    void displayQueueStats() const;

    double getTotalQueueValue() const;
    int getHighestScore() const;
    double getAverageScore() const;
    int getOrderCountByStatus(OrderStatus status) const;

    bool removeOrder(int orderId);
    bool cancelOrder(int orderId);
    
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
    
    std::vector<std::shared_ptr<Order>> dequeueAll();
    std::vector<std::shared_ptr<Order>> dequeueN(int n);
};

#endif