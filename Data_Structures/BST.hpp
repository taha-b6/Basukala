#ifndef BST_HPP
#define BST_HPP

#include <iostream>
#include <string>
#include <fstream>

//==============================================================================================//
//                                   TEMPLATE STRUCTURE                                         //
//==============================================================================================//

template <typename T>
struct Node{
    T data;
    Node* left;
    Node* right;
    Node(T value) : data(value), left(nullptr), right(nullptr) {}
};

//==============================================================================================//
//                                      TEMPLATE CLASS                                          //
//==============================================================================================//

template <typename T>
class BST{

private:

    Node<T>* root;


    Node<T>* insert(Node<T>* node, T value){
        if (node == nullptr) return new Node<T>(value);
        if (value < node->data)
            node->left = insert(node->left, value);
        else if (value > node->data)
            node->right = insert(node->right, value);
        return node;
    }
 
    Node<T>* search(Node<T>* node, std::string name){
        if (node == nullptr || node->data.getName() == name)
            return node;
        if (name < node->data.getName())
            return search(node->left, name);
        return search(node->right, name);
    }

        Node<T>* findMin(Node<T>* node){
        while (node && node->left != nullptr) node = node->left;
        return node;
    }

    
public:

    BST() : root(nullptr){}


    void insert(T value){ root = insert(root, value); }


    T* search(std::string name){
        Node<T>* result = search(root, name);
        return (result != nullptr) ? &(result->data) : nullptr;
    }
};
#endif