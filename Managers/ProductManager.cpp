#include "ProductManager.hpp"
#include <iostream>
#include <fstream>
#include <sstream>

//=========================================================================================================//
//                                        CATEGORY SEARCH METHOD                                           //
//=========================================================================================================//

BST<Product>* ProductManager::getTreeByCategory(std::string category){
    if (category == "Digital") return &digitalTree;
    if (category == "Clothing") return &clothingTree;
    if (category == "Beauty") return &beautyTree;
    if (category == "Market") return &marketTree;
    if (category == "Book") return &bookTree;
    return nullptr;
}

//=========================================================================================================//
//                                              ADDING METHOD                                              //
//=========================================================================================================//

void ProductManager::addProduct(int id, std::string name, double price, int stock, std::string category){
    BST<Product>* targetTree = getTreeByCategory(category);
    if (targetTree) {
        Product newProd(id, name, price, stock, category);
        targetTree->insert(newProd);
        autocompleteSystem.insert(name);
    }
}

//=========================================================================================================//
//                                             REMOVING METHOD                                             //
//=========================================================================================================//

void ProductManager::removeProduct(std::string name, std::string category){
    BST<Product>* targetTree = getTreeByCategory(category);
    if (targetTree) targetTree->remove(name);
}

//=========================================================================================================//
//                                            NAME SEARCH METHOD                                           //
//=========================================================================================================//

Product* ProductManager::findProductByName(std::string name){
    Product* p = nullptr;
    if ((p = digitalTree.search(name))) return p;
    if ((p = clothingTree.search(name))) return p;
    if ((p = beautyTree.search(name))) return p;
    if ((p = marketTree.search(name))) return p;
    if ((p = bookTree.search(name))) return p;
    return nullptr;
}

//=========================================================================================================//
//                                                                                                         //
//=========================================================================================================//

std::vector<std::string> ProductManager::getSearchSuggestions(std::string prefix){
    return autocompleteSystem.getSuggestions(prefix);
}

//=========================================================================================================//
//                                              DISPLAY METHOD                                             //
//=========================================================================================================//

void ProductManager::showCategory(std::string category){
    BST<Product>* targetTree = getTreeByCategory(category);
    if (targetTree) {
        std::cout << "\n--- Category: " << category << " ---\n";
        targetTree->displayAll();
    }
}

//=========================================================================================================//
//                                            DISPLAY METHOD(ALL)                                          //
//=========================================================================================================//

void ProductManager::showAllProducts(){
    showCategory("Digital");
    showCategory("Clothing");
    showCategory("Beauty");
    showCategory("Market");
    showCategory("Book");
}

//=========================================================================================================//
//                                             SAVE TO FILE METHOD                                         //
//=========================================================================================================//

void ProductManager::saveToFile(const std::string& filename){
    std::ofstream file(filename);
    if (file.is_open()) {
        digitalTree.saveAll(file);
        clothingTree.saveAll(file);
        beautyTree.saveAll(file);
        marketTree.saveAll(file);
        bookTree.saveAll(file);
        file.close();
        std::cout << "Inventory saved to " << filename << " successfully.\n";
    }
}

//=========================================================================================================//
//                                            LOAD FROM FILE METHOD                                        //
//=========================================================================================================//

void ProductManager::loadFromFile(const std::string& filename){
    std::ifstream file(filename);
    if (!file.is_open()) return;

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        std::stringstream ss(line);
        std::string idStr, name, priceStr, stockStr, cat, salesStr;

        std::getline(ss, idStr, ',');
        std::getline(ss, name, ',');
        std::getline(ss, priceStr, ',');
        std::getline(ss, stockStr, ',');
        std::getline(ss, cat, ',');
        std::getline(ss, salesStr, ',');

        addProduct(std::stoi(idStr), name, std::stod(priceStr), std::stoi(stockStr), cat);

        Product* p = findProductByName(name);
        if (p) p->incrementSales(std::stoi(salesStr));
    }
    file.close();
    std::cout << "Inventory loaded from " << filename << ".\n";
}