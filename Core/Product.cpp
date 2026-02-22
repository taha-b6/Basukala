#include "Product.hpp"
#include <iostream>
#include <iomanip>

//==================================================================================//
//                                  CONSTRUCTOR                                     //
//==================================================================================//

Product::Product(int id, std::string name, double price, int stock, std::string category)
: id(id), name(name), price(price), stock(stock), category(category), salesCount(0) {}

//==================================================================================//
//                                     GETTERS                                      //
//==================================================================================//

int Product::getId() const { return id; }
std::string Product::getName() const { return name; }
double Product::getPrice() const { return price; }
int Product::getStock() const { return stock; }
int Product::getSalesCount() const { return salesCount; }
std::string Product::getCategory() const { return category; }

//==================================================================================//
//                                  OTHER METHODS                                   //
//==================================================================================//

void Product::setStock(int newStock) { stock = newStock; }
void Product::incrementSales(int count) { salesCount += count; }

void Product::display() const {
    std::cout << "ID: " << std::left << std::setw(5) << id 
              << "| Name: " << std::setw(15) << name 
              << "| Price: " << std::setw(10) << price 
              << "| Stock: " << std::setw(5) << stock 
              << "| Sales: " << salesCount << std::endl;
}

//==================================================================================//
//                                  FILE METHOD                                     //
//==================================================================================//

std::string Product::getFileData() const{
    return std::to_string(id) + "," + name + "," + std::to_string(price) + "," + 
           std::to_string(stock) + "," + category + "," + std::to_string(salesCount);
}

//==================================================================================//
//                                    OPERATORS                                     //
//==================================================================================//

bool Product::operator<(const Product& other) const { return this->name < other.name; }
bool Product::operator>(const Product& other) const { return this->name > other.name; }