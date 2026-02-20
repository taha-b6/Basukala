#ifndef HASHTABLE_H
#define HASHTABLE_H

#include <iostream>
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
    
    void insert(const K& key, const V& value) {}
        
    const V* get(const K& key) const {}
    
    bool contains(const K& key) const {}
    
    bool remove(const K& key) {}
    
    std::vector<V> getValues() const {}
    
    std::vector<K> getKeys() const {}
    
    void clear() {}
    
    int getSize() const {}
    bool isEmpty() const {}
    
    void displayStats() const {}
};

#endif