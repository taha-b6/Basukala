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
};

#endif