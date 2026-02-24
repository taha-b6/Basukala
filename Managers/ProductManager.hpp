#ifndef PRODUCT_MANAGER_HPP
#define PRODUCT_MANAGER_HPP

#include "BST.hpp"
#include "Product.hpp"
#include "Trie.hpp"
#include <vector>
#include <string>

//=========================================================================================================//
//                                          PRODUCT MANAGER CLASS                                          //
//=========================================================================================================//

class ProductManager{

private:

    BST<Product> digitalTree;
    BST<Product> clothingTree;
    BST<Product> beautyTree;
    BST<Product> marketTree;
    BST<Product> bookTree;
    Trie autocompleteSystem;

    BST<Product>* getTreeByCategory(std::string category);

public:

    void addProduct(int id, std::string name, double price, int stock, std::string category);
    void removeProduct(std::string name, std::string category);
    Product* findProductByName(std::string name);
    std::vector<std::string> getSearchSuggestions(std::string prefix);
    
    
    void showCategory(std::string category);
    void showAllProducts();


    void saveToFile(const std::string& filename);
    void loadFromFile(const std::string& filename);
};

#endif