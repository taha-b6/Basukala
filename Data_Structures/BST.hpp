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

//==============================================================================//
//                                INSERT METHOD                                 //
//==============================================================================//

    Node<T>* insert(Node<T>* node, T value){
        if (node == nullptr) return new Node<T>(value);
        if (value < node->data)
            node->left = insert(node->left, value);
        else if (value > node->data)
            node->right = insert(node->right, value);
        return node;
    }

//==============================================================================//
//                                SEARCH METHOD                                 //
//==============================================================================//
 
    Node<T>* search(Node<T>* node, std::string name){
        if (node == nullptr || node->data.getName() == name)
            return node;
        if (name < node->data.getName())
            return search(node->left, name);
        return search(node->right, name);
    }

//==============================================================================//
//                               MINIMUM METHOD                                 //
//==============================================================================//

        Node<T>* findMin(Node<T>* node){
        while (node && node->left != nullptr) node = node->left;
        return node;
    }

//==============================================================================//
//                                REMOVE METHOD                                 //
//==============================================================================//

        Node<T>* remove(Node<T>* node, std::string name){
        if (node == nullptr) return nullptr;
        if (name < node->data.getName())
            node->left = remove(node->left, name);
        else if (name > node->data.getName())
            node->right = remove(node->right, name);
        else {
            if (node->left == nullptr) {
                Node<T>* temp = node->right;
                delete node;
                return temp;
            } else if (node->right == nullptr) {
                Node<T>* temp = node->left;
                delete node;
                return temp;
            }
            Node<T>* temp = findMin(node->right);
            node->data = temp->data;
            node->right = remove(node->right, temp->data.getName());
        }
        return node;
    }

//==============================================================================//
//                               DISPLAY METHOD                                 //
//==============================================================================//

    void displayInOrder(Node<T>* node){
        if (node == nullptr) return;
        displayInOrder(node->left);
        node->data.display();
        displayInOrder(node->right);
    }

//==============================================================================//
//                                FILE  METHOD                                  //
//==============================================================================//

        void saveInOrder(Node<T>* node, std::ofstream& file){
        if (node == nullptr) return;
        saveInOrder(node->left, file);
        
        // داده‌ها را با فرمت CSV (جدا شده با کاما) در فایل می‌نویسیم
        // فرض می‌کنیم کلاس Product متد getFileData() دارد که رشته‌ای مثل "101,Laptop,..." برمی‌گرداند
        file << node->data.getFileData() << std::endl; 
        
        saveInOrder(node->right, file);
    }

public:

//=================================================================

    BST() : root(nullptr){}

//=================================================================

    void insert(T value){ root = insert(root, value); }

//=================================================================

    T* search(std::string name){
        Node<T>* result = search(root, name);
        return (result != nullptr) ? &(result->data) : nullptr;
    }

//=================================================================

    void remove(std::string name){ root = remove(root, name); }

//=================================================================

    void displayAll(){
        if (root == nullptr) { std::cout << "Tree is empty!" << std::endl; return; }
        displayInOrder(root);
    }

//=================================================================

    void saveAll(std::ofstream& file){
        saveInOrder(root, file);
    }

//=================================================================

};
#endif