#ifndef DELIVERY_MANAGER_HPP
#define DELIVERY_MANAGER_HPP

#include "Graph.hpp"
#include <vector>
#include <map>
#include <string>

//=========================================================================================================//
//                                       DELIVERY MANAGER CLASS                                            //
//=========================================================================================================//

class DeliveryManager{

private:

    Graph map;

    void printPath(std::map<std::string, std::string>& previous, std::string currentCity);

public:

void setupMap();

    void findShortestPath(std::string startCity, std::string endCity);
};


#endif