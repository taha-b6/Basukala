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

//=========================================================================================================//
//                                                                                                         //
//=========================================================================================================//

void DeliveryManager::findShortestPath(std::string startCity, std::string endCity){

    if(map.getAdjacencyList().find(startCity) == map.getAdjacencyList().end() || 
        map.getAdjacencyList().find(endCity) == map.getAdjacencyList().end()){
        std::cout << "Error: One or both cities do not exist on the map!\n";
        return;
    }

    std::map<std::string, int> distances;
    std::map<std::string, std::string> previous;
    std::set<std::pair<int, std::string>> nodes;

    for(auto const& [city, _] : map.getAdjacencyList()){
        distances[city] = std::numeric_limits<int>::max();
        if(city == startCity) distances[city] = 0;
        nodes.insert({distances[city], city});
    }

    while(!nodes.empty()){
        std::string current = nodes.begin()->second;
        nodes.erase(nodes.begin());

        if (current == endCity) 
            break;

        for(auto const& edge : map.getAdjacencyList().at(current)){
            int newDist = distances[current] + edge.weight;
            if (newDist < distances[edge.destination]) {
                nodes.erase({distances[edge.destination], edge.destination});
                distances[edge.destination] = newDist;
                previous[edge.destination] = current;
                nodes.insert({newDist, edge.destination});
            }
        }
    }


    if(distances[endCity] == std::numeric_limits<int>::max()){
        std::cout << "No path found between " << startCity << " and " << endCity << ".\n";}

    else{
        std::cout << "\n================ LOGISTICS REPORT ================" << std::endl;
        std::cout << "Origin City:      " << startCity << std::endl;
        std::cout << "Destination:      " << endCity << std::endl;
        std::cout << "Total Distance:   " << distances[endCity] << " km" << std::endl;
        std::cout << "Optimal Route:    ";
        printPath(previous, endCity);
        std::cout << "\n==================================================" << std::endl;
    }
}

//=========================================================================================================//
//                                                                                                         //
//=========================================================================================================//

void DeliveryManager::setupMap(){

    map.addCity("Bimsy");
    map.addCity("Garoua"); 
    map.addCity("Debrecen");
    map.addCity("Lae"); 
    map.addCity("Merribell"); 
    map.addCity("Wimble");
    map.addCity("Aguascalientes"); 
    map.addCity("Froli"); 
    map.addCity("Tainan");
    map.addCity("Honiara"); 
    map.addCity("Twinklehollow"); 
    map.addCity("Trinkleby");

    map.addRoute("Garoua", "Bimsy", 2);
    map.addRoute("Garoua", "Wimble", 5);
    map.addRoute("Bimsy", "Debrecen", 5);
    map.addRoute("Debrecen", "Trinkleby", 3);
    map.addRoute("Debrecen", "Twinklehollow", 4);
    map.addRoute("Debrecen", "Honiara", 6);
    map.addRoute("Debrecen", "Merribell", 4);
    map.addRoute("Lae", "Merribell", 1);
    map.addRoute("Merribell", "Wimble", 2);
    map.addRoute("Merribell", "Aguascalientes", 3);
    map.addRoute("Wimble", "Froli", 3);
    map.addRoute("Wimble", "Aguascalientes", 5);
    map.addRoute("Froli", "Aguascalientes", 4);
    map.addRoute("Aguascalientes", "Tainan", 2);
    map.addRoute("Aguascalientes", "Honiara", 4);
    map.addRoute("Aguascalientes", "Twinklehollow", 10);
    map.addRoute("Honiara", "Twinklehollow", 8);

    std::cout << "Logistics Map correctly loaded with selected coordinates.\n";
}