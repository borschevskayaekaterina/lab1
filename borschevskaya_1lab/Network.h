#pragma once
#include <unordered_map>
#include <iostream>
#include <fstream>
#include "CompressorStation.h"
#include "Pipe.h"
#include "ShortestPath.h"

class Network {
private:
    GraphType graph;

    std::unordered_map<int, CompressorStation>& stations;
    std::unordered_map<int, Pipe>& pipes;

public:
    Network(std::unordered_map<int, CompressorStation>& st,
        std::unordered_map<int, Pipe>& pi);

    void connectStations();
    void topologicalSort() const;

    void viewNetwork() const;      
    void manageNetwork();          

    void saveToFile(std::ofstream& fout) const;
    void loadFromFile(std::ifstream& fin);

    void clear();

    const GraphType& getGraph() const { return graph; }
};

