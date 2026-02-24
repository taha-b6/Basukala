#include "DeliveryManager.hpp"
#include <iostream>
#include <algorithm>
#include <set>
#include <limits>

//=========================================================================================================//
//                                                                                                         //
//=========================================================================================================//

void DeliveryManager::printPath(std::map<std::string, std::string>& previous, std::string currentCity){

    if (previous.find(currentCity) == previous.end()) {
        std::cout << currentCity;
        return;
    }
    
    printPath(previous, previous[currentCity]);
    std::cout << " -> " << currentCity;
}
