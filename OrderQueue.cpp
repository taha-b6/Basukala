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

void OrderQueue::displayAllOrders() const {
    if (isEmpty()) {
        std::cout << "No orders in the queue.\n";
        return;
    }
    
    std::cout << "\n========================================\n";
    std::cout << "     ORDER QUEUE (" << size() << " pending orders)\n";
    std::cout << "========================================\n";
    
    std::vector<HeapNode> sortedHeap = heap;
    std::sort(sortedHeap.begin(), sortedHeap.end(),
        [](const HeapNode& a, const HeapNode& b) {
            if (a.order->getUserScore() != b.order->getUserScore()) {
                return a.order->getUserScore() > b.order->getUserScore();
            }
            return a.insertionOrder < b.insertionOrder;
        });
    
    std::cout << std::left << std::setw(10) << "ORDER #" << std::setw(15) << "CUSTOMER" << std::setw(10) << "SCORE" << std::setw(20) << "DESTINATION" << std::setw(10) << "ITEMS" << std::setw(12) << "PRIORITY" << "\n";
    std::cout << std::string(77, '-') << "\n";
    
    for (size_t i = 0; i < sortedHeap.size(); ++i) {
        const auto& node = sortedHeap[i];
        if (node.order) {
            std::string priority;
            if (node.order->getUserScore() >= 200) {
                priority = "CRITICAL";
            }
            else if (node.order->getUserScore() >= 100) {
                priority = "HIGH";
            }
            else if (node.order->getUserScore() >= 50) {
                priority = "MEDIUM";
            }
            else {
                priority = "LOW";
            }
            
            std::cout << std::left << std::setw(10) << ("#" + std::to_string(node.order->getOrderId())) << std::setw(15) << node.order->getUsername() << std::setw(10) << node.order->getUserScore() << std::setw(20) << node.order->getDestinationCity() << std::setw(10) << node.order->getProductCount() << std::setw(12) << priority << "\n";
        }
    }
    
    displayQueueStats();
}

void OrderQueue::displayPendingOrders() const {
    if (isEmpty()) {
        std::cout << "No pending orders.\n";
        return;
    }
    
    std::cout << "\nPENDING ORDERS (" << size() << "):\n";
    for (size_t i = 0; i < heap.size(); ++i) {
        if (heap[i].order) {
            std::cout << "  " << (i + 1) << ". ";
            heap[i].order->displaySummary();
        }
    }
}

void OrderQueue::displayQueueStats() const {
    std::cout << "\nQUEUE STATISTICS:\n";
    std::cout << "Pending Orders: " << size() << "\n";
    std::cout << "Total Processed: " << totalProcessed << "\n";
    std::cout << "Total Value: $" << std::fixed << std::setprecision(2) << getTotalQueueValue() << "\n";
    std::cout << "Highest Score: " << getHighestScore() << "\n";
    std::cout << "Average Score: " << std::fixed << std::setprecision(1) << getAverageScore() << "\n";
    
    int critical = 0, high = 0, medium = 0, low = 0;
    for (const auto& node : heap) {
        if (node.order) {
            int score = node.order->getUserScore();
            if (score >= 200) critical++;
            else if (score >= 100) high++;
            else if (score >= 50) medium++;
            else low++;
        }
    }
    
    std::cout << "Priority Distribution:\n";
    std::cout << "Critical (" << critical << ")\n";
    std::cout << "High (" << high << ")\n";
    std::cout << "Medium (" << medium << ")\n";
    std::cout << "Low (" << low << ")\n";
}

double OrderQueue::getTotalQueueValue() const {
    double total = 0.0;
    for (const auto& node : heap) {
        if (node.order) {
            total += node.order->getTotalPrice();
        }
    }
    return total;
}

int OrderQueue::getHighestScore() const {
    if (isEmpty()) {
        return 0;
    }
    
    int highest = 0;
    for (const auto& node : heap) {
        if (node.order && node.order->getUserScore() > highest) {
            highest = node.order->getUserScore();
        }
    }
    return highest;
}

double OrderQueue::getAverageScore() const {
    if (isEmpty()) {
        return 0.0;
    }
    
    int total = 0;
    for (const auto& node : heap) {
        if (node.order) {
            total += node.order->getUserScore();
        }
    }
    return (static_cast<double>(total) / heap.size());
}

int OrderQueue::getOrderCountByStatus(OrderStatus status) const {
    int count = 0;
    for (const auto& node : heap) {
        if (node.order && node.order->getStatus() == status) {
            count++;
        }
    }
    return count;
}

bool OrderQueue::removeOrder(int orderId) {
    for (size_t i = 0; i < heap.size(); ++i) {
        if (heap[i].order && heap[i].order->getOrderId() == orderId) {
            heap[i] = heap.back();
            heap.pop_back();
            
            if (i < heap.size()) {
                heapifyDown(i);
                heapifyUp(i);
            }
            
            std::cout << "Order #" << orderId << " removed from queue.\n";
            return true;
        }
    }
    
    std::cout << "Order #" << orderId << " not found in queue.\n";
    return false;
}

bool OrderQueue::cancelOrder(int orderId) {
    auto order = findOrder(orderId);
    if (order) {
        order->markAsCancelled();
        return removeOrder(orderId);
    }
    return false;
}