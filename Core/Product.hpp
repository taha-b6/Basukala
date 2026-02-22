#ifndef PRODUCT_HPP
#define PRODUCT_HPP

#include <iostream>
#include <string>

//=========================================================================================================//
//                                           CLASS PRODUCT                                                 //
//=========================================================================================================//

class Product{

private:

    int id;
    std::string name;
    double price;
    int stock;
    int salesCount;
    std::string category;


public:

//==================================================================================//
//                                  CONSTRUCTOR                                     //
//==================================================================================//

    Product(int id, std::string name, double price, int stock, std::string category);

//==================================================================================//
//                                     GETTERS                                      //
//==================================================================================//
    
    int getId() const;
    std::string getName() const;
    double getPrice() const;
    int getStock() const;
    int getSalesCount() const;
    std::string getCategory() const;

//==================================================================================//
//                                  OTHER METHODS                                   //
//==================================================================================//

    void setStock(int newStock);
    void incrementSales(int count);
    void display() const;
    std::string getFileData() const;

//==================================================================================//
//                                    OPERATORS                                     //
//==================================================================================//

    bool operator<(const Product& other) const;
    bool operator>(const Product& other) const;

};

#endif