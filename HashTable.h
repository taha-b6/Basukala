#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
#include <string>
#include <functional>
#include <vector>  

template<typename K, typename V>
class HashTable {
private:
    struct HashNode {
        K key;
        V value;
        bool isDeleted;
        
        HashNode(const K& k, const V& v) : key(k), value(v), isDeleted(false) {}
    };
    
    HashNode** table;
    int capacity = 101;
    int size;
    
    int hashFunction(const K& key) const {
        return std::hash<K>{}(key) % capacity;
    }
    
    int findIndex(const K& key) const {
        int index = hashFunction(key);
        int originalIndex = index;
        
        while (table[index] != nullptr) {
            if (!table[index]->isDeleted && table[index]->key == key) {
                return index;
            }
            index = (index + 1) % capacity;
            if (index == originalIndex){
                break;
            }
        }
        return -1;
    }
    
public:
    HashTable() : size(0) {
        table = new HashNode*[capacity];
        for (int i = 0; i < capacity; i++) {
            table[i] = nullptr;
        }
    }
    
    ~HashTable() {
        for (int i = 0; i < capacity; i++) {
            if (table[i] != nullptr) {
                delete table[i];
            }
        }
        delete[] table;
    }
    
    void insert(const K& key, const V& value) {
        remove(key);
        
        int index = hashFunction(key);
        while (table[index] != nullptr && !table[index]->isDeleted) {
            index = (index + 1) % capacity;
        }
        
        if (table[index] == nullptr) {
            table[index] = new HashNode(key, value);
        } else {
            table[index]->key = key;
            table[index]->value = value;
            table[index]->isDeleted = false;
        }
        size++;
    }
    
    const V* get(const K& key) const {
        int index = findIndex(key);
        if (index != -1) {
            return &(table[index]->value);
        }
        return nullptr;
    }
    
    bool contains(const K& key) const {
        return findIndex(key) != -1;
    }
    
    bool remove(const K& key) {
        int index = findIndex(key);
        if (index != -1) {
            table[index]->isDeleted = true;
            size--;
            return true;
        }
        return false;
    }
    
    std::vector<V> getValues() const {
        std::vector<V> values;
        for (int i = 0; i < capacity; i++) {
            if (table[i] != nullptr && !table[i]->isDeleted) {
                values.push_back(table[i]->value);
            }
        }
        return values;
    }
    
    std::vector<K> getKeys() const {
        std::vector<K> keys;
        for (int i = 0; i < capacity; i++) {
            if (table[i] != nullptr && !table[i]->isDeleted) {
                keys.push_back(table[i]->key);
            }
        }
        return keys;
    }
    
    void clear() {
        for (int i = 0; i < capacity; i++) {
            if (table[i] != nullptr) {
                delete table[i];
                table[i] = nullptr;
            }
        }
        size = 0;
    }
    
    int getSize() const { 
        return size; 
    }
    bool isEmpty() const { 
        return size == 0; 
    }
    
    void displayStats() const {
        std::cout << "HashTable Stats:\n";
        std::cout << "  Elements: " << size << "\n";
        std::cout << "  Capacity: " << capacity << "\n";
        std::cout << "  Load Factor: " << (double)size / capacity << "\n";
    }
};

#endif