#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <vector>
#include <list>
#include <string>
#include <map>
#include <limits>
#include <queue>

//==============================================================================================//
//                                         STRUCTURE                                            //
//==============================================================================================//

struct Edge{
    std::string destination;
    int weight;
};

//==============================================================================================//
//                                           CLASS                                              //
//==============================================================================================//

class Graph{

private:

    std::map<std::string, std::list<Edge>> adjacencyList;

public:

    void addCity(std::string cityName){
        if (adjacencyList.find(cityName) == adjacencyList.end()){
            adjacencyList[cityName] = std::list<Edge>();
        }
    }

//===============================================================================//
//                                                                               //
//===============================================================================//

    void addRoute(std::string city1, std::string city2, int distance){
        adjacencyList[city1].push_back({city2, distance});
        adjacencyList[city2].push_back({city1, distance});
    }

//===============================================================================//
//                                                                               //
//===============================================================================//

    const std::map<std::string, std::list<Edge>>& getAdjacencyList() const{
        return adjacencyList;
    }   

//===============================================================================//
//                                                                               //
//===============================================================================//

};
#endif