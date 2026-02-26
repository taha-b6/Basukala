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