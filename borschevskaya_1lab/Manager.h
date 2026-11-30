#pragma once
#include <unordered_map>
#include <vector>
#include <string>
#include "Pipe.h"
#include "CompressorStation.h"
#include "Network.h"

class Manager {
private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, CompressorStation> stations;
    
    Network network;

    std::vector<int> findPipes();
    std::vector<int> findStations();

public:
    Manager();

    void addPipe();
    void addStation();
    void viewAll();
    void managePipes();
    void manageStations();
    void controlSingleStation();
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);

    void connectStations();
    void topologicalSort();

    void viewNetwork();   
    void manageNetwork();

    void shortestPath();
    void maxFlow();
};