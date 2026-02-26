#include "OrderQueue.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <fstream>
#include <sstream>

OrderQueue::OrderQueue() : nextInsertionOrder(0), totalProcessed(0) {}

void OrderQueue::heapifyUp(int index) {
    while (index > 0) {
        int parentIndex = parent(index);
        
        if (heap[index] < heap[parentIndex]) {
            std::swap(heap[index], heap[parentIndex]);
            index = parentIndex;
        } else {
            break;
        }
    }
}

void OrderQueue::heapifyDown(int index) {
    int heapSize = heap.size();
    
    while (true) {
        int left = leftChild(index);
        int right = rightChild(index);
        int largest = index;
        
        if (left < heapSize && heap[left] < heap[largest]) {
            largest = left;
        }
        
        if (right < heapSize && heap[right] < heap[largest]) {
            largest = right;
        }
        
        if (largest != index) {
            std::swap(heap[index], heap[largest]);
            index = largest;
        } else {
            break;
        }
    }
}

int OrderQueue::parent(int index) const {
    return (index - 1) / 2;
}

int OrderQueue::leftChild(int index) const {
    return 2 * index + 1;
}

int OrderQueue::rightChild(int index) const {
    return 2 * index + 2;
}

void OrderQueue::enqueue(const std::shared_ptr<Order>& order) {
    if (!order) {
        std::cerr << "Error: Cannot enqueue null order!\n";
        return;
    }
    
    order->setStatus(ORDER_PENDING);
    
    heap.push_back(HeapNode(order, nextInsertionOrder++));
    heapifyUp(heap.size() - 1);
    
    std::cout << "Order #" << order->getOrderId() << " added to queue (Priority Score: " << order->getUserScore() << ", Position: " << size() << ")\n";
}

std::shared_ptr<Order> OrderQueue::dequeue() {
    if (isEmpty()) {
        return nullptr;
    }
    
    std::shared_ptr<Order> highestPriority = heap[0].order;
    
    heap[0] = heap.back();
    heap.pop_back();
    
    if (!isEmpty()) {
        heapifyDown(0);
    }
    
    totalProcessed++;
    highestPriority->markAsDelivered();
    
    return highestPriority;
}

std::shared_ptr<Order> OrderQueue::peek() const {
    if (isEmpty()) {
        return nullptr;
    }
    return heap[0].order;
}

bool OrderQueue::isEmpty() const {
    return heap.empty();
}

int OrderQueue::size() const {
    return heap.size();
}

int OrderQueue::getPendingCount() const {
    return heap.size();
}

int OrderQueue::getTotalProcessed() const {
    return totalProcessed;
}

void OrderQueue::clear() {
    heap.clear();
    nextInsertionOrder = 0;
}

bool OrderQueue::contains(int orderId) const {
    for (const auto& node : heap) {
        if (node.order && node.order->getOrderId() == orderId) {
            return true;
        }
    }
    return false;
}

std::shared_ptr<Order> OrderQueue::findOrder(int orderId) const {
    for (const auto& node : heap) {
        if (node.order && node.order->getOrderId() == orderId) {
            return node.order;
        }
    }
    return nullptr;
}

std::vector<std::shared_ptr<Order>> OrderQueue::getOrdersByUser(const std::string& username) const {
    std::vector<std::shared_ptr<Order>> userOrders;
    
    for (const auto& node : heap) {
        if (node.order && node.order->getUsername() == username) {
            userOrders.push_back(node.order);
        }
    }
    
    std::sort(userOrders.begin(), userOrders.end(), [](const std::shared_ptr<Order>& a, const std::shared_ptr<Order>& b) {
            return a->getUserScore() > b->getUserScore();
        });
    
    return userOrders;
}

std::vector<std::shared_ptr<Order>> OrderQueue::getOrdersByDestination(const std::string& city) const {
    std::vector<std::shared_ptr<Order>> cityOrders;
    
    for (const auto& node : heap) {
        if (node.order && node.order->getDestinationCity() == city) {
            cityOrders.push_back(node.order);
        }
    }
    
    return cityOrders;
}