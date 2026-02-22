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

