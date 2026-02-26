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
public:
    OrderQueue();
};

#endif