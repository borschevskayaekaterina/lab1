#pragma once
#include <iostream>
#include <unordered_map>
#include <vector>
#include <fstream>
#include <utility>
#include "CompressorStation.h"
#include "Pipe.h"

class Network {
private:
    std::unordered_map<int, std::vector<std::pair<int, int>>> graph;

    std::unordered_map<int, CompressorStation>& stations;
    std::unordered_map<int, Pipe>& pipes;

public:
    Network(std::unordered_map<int, CompressorStation>& st, std::unordered_map<int, Pipe>& pi);

    void connectStations();
    void viewNetwork() const;
    void manageNetwork();
    void saveToFile(std::ofstream& fout) const;
    void loadFromFile(std::ifstream& fin);
    void clear();

    void topologicalSort() const;
    void findShortestPath(int startId, int endId) const;
    void calculateMaxFlow(int sourceId, int sinkId) const;
};