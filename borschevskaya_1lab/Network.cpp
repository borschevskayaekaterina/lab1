#include "Network.h"
#include "Utils.h"
#include <queue>
#include <limits>
#include <algorithm>

using namespace std;

Network::Network(unordered_map<int, CompressorStation>& st, unordered_map<int, Pipe>& pi)
    : stations(st), pipes(pi) {
}

void Network::clear() {

    graph.clear();

    for (auto& pair : pipes) {
        pair.second.setBusy(false);
    }
}

void Network::connectStations() {
    if (stations.size() < 2) { cout << "Нужно минимум 2 КС.\n"; return; }

    int fromId = readInt("Введите ID КС (вход): ");
    int toId = readInt("Введите ID КС (выход): ");

    if (stations.find(fromId) == stations.end() || stations.find(toId) == stations.end()) {
        cout << "Ошибка! Неверный ID.\n"; return;
    }
    if (fromId == toId) { cout << "Нельзя соединить саму с собой.\n"; return; }

    for (const auto& edge : graph[fromId]) {
        if (edge.first == toId) { cout << "Соединение уже существует!\n"; return; }
    }

    int diam = readInt("Введите диаметр (500, 700, 1000, 1400): ");
    int foundPipeId = -1;
    for (auto& pair : pipes) {
        if (pair.second.getDiameter() == diam && !pair.second.isBusyPipe() && !pair.second.isRepairing()) {
            foundPipeId = pair.first; break;
        }
    }

    if (foundPipeId == -1) {
        cout << "Свободной трубы нет. Создаем новую.\n";
        string newName = readLine("Введите название новой трубы: ");
        double newLength = readDouble("Введите длину (км): ");
        while (newLength <= 0) newLength = readDouble("Ошибка! Введите длину (км): ");

        Pipe newPipe;
        newPipe.setDiameter(diam);
        newPipe.setName(newName);
        newPipe.setLength(newLength);
        pipes.emplace(newPipe.getId(), newPipe);
        foundPipeId = newPipe.getId();
    }

    pipes.at(foundPipeId).setBusy(true);

    graph[fromId].push_back({ toId, foundPipeId });
    cout << "Успешно соединено: " << fromId << " -> " << toId << "\n";
}

void Network::viewNetwork() const {
    if (graph.empty()) { cout << "Сеть пуста.\n"; return; }
    cout << "\n=== Текущая сеть ===\n";
    for (const auto& outEdge : graph) {
        int fromId = outEdge.first;
        for (const auto& edge : outEdge.second) {
            int toId = edge.first;
            int pipeId = edge.second;
            cout << "КС " << stations.at(fromId).getName() << " -> КС "
                << stations.at(toId).getName() << " (Труба ID: " << pipeId << ")\n";
        }
    }
}

void Network::manageNetwork() {
    if (graph.empty()) { cout << "Сеть пуста.\n"; return; }
    int fromId = readInt("Введите ID КС (вход): ");
    int toId = readInt("Введите ID КС (выход): ");

    if (stations.find(fromId) == stations.end() ||
        stations.find(toId) == stations.end()) {

        cout << "КС не найдена.\n";
        return;
    }

    if (graph.find(fromId) == graph.end()) {
        cout << "Соединения не существует.\n";
        return;
    }

    auto& edges = graph[fromId];
    auto it = find_if(edges.begin(), edges.end(), [toId](const pair<int, int>& e) {
        return e.first == toId;
        });

    if (it != edges.end()) {
        int pipeId = it->second;
        if (pipes.find(pipeId) != pipes.end()) pipes.at(pipeId).setBusy(false);
        edges.erase(it);
        cout << "Соединение удалено.\n";
    }
    else {
        cout << "Соединения не существует.\n";
    }
}

void Network::saveToFile(ofstream& fout) const {
    fout << graph.size() << "\n";
    for (const auto& outEdge : graph) {
        fout << outEdge.first << " " << outEdge.second.size() << "\n";
        for (const auto& edge : outEdge.second) {
            fout << edge.first << " " << edge.second << "\n";
        }
    }
}

void Network::loadFromFile(ifstream& fin) {
    clear();
    int nodeCount;
    fin >> nodeCount;
    fin.ignore(10000, '\n');
    for (int i = 0; i < nodeCount; ++i) {
        int fromId, edgeCount;
        fin >> fromId >> edgeCount;
        fin.ignore(10000, '\n');
        for (int j = 0; j < edgeCount; ++j) {
            int toId, pipeId;
            fin >> toId >> pipeId;
            fin.ignore(10000, '\n');
            if (pipes.find(pipeId) != pipes.end() &&
                stations.find(fromId) != stations.end() &&
                stations.find(toId) != stations.end()) {

                graph[fromId].push_back({ toId, pipeId });

                pipes.at(pipeId).setBusy(true);
            }
        }
    }
}


void Network::topologicalSort() const {
    if (graph.empty()) { cout << "Сеть пуста.\n"; return; }

    unordered_map<int, int> inDegree;
    for (const auto& pair : stations) inDegree[pair.first] = 0;

    for (const auto& outEdge : graph) {
        for (const auto& edge : outEdge.second) {
            inDegree[edge.first]++;
        }
    }

    queue<int> q;
    for (const auto& pair : inDegree) {
        if (pair.second == 0) q.push(pair.first);
    }

    vector<int> sortedOrder;
    while (!q.empty()) {
        int u = q.front(); q.pop();
        sortedOrder.push_back(u);
        if (graph.find(u) != graph.end()) {
            for (const auto& edge : graph.at(u)) {
                int v = edge.first;
                inDegree[v]--;
                if (inDegree[v] == 0) q.push(v);
            }
        }
    }

    if (sortedOrder.size() != stations.size()) { cout << "Ошибка: В сети есть цикл!\n"; return; }
    for (int id : sortedOrder) cout << stations.at(id).getName() << " -> ";
    cout << "Конец\n";
}


void Network::findShortestPath(int startId, int endId) const {

    if (stations.find(startId) == stations.end() ||
        stations.find(endId) == stations.end()) {

        cout << "Ошибка! КС не найдена.\n";
        return;
    }

    unordered_map<int, double> dist;
    unordered_map<int, int> parent;

    for (const auto& pair : stations) {
        dist[pair.first] = numeric_limits<double>::max();
    }

    dist[startId] = 0;

    priority_queue<pair<double, int>,vector<pair<double, int>>,greater<pair<double, int>>> pq;

    pq.push({ 0, startId });

    while (!pq.empty()) {

        int u = pq.top().second;
        double d = pq.top().first;
        pq.pop();

        if (d > dist[u])
            continue;

        if (u == endId)
            break;

        if (graph.find(u) == graph.end())
            continue;

        for (const auto& edge : graph.at(u)) {

            int v = edge.first;
            int pipeId = edge.second;

            if (pipes.find(pipeId) == pipes.end())
                continue;

            double weight = pipes.at(pipeId).getWeight();

            if (weight == numeric_limits<double>::infinity())
                continue;

            if (dist[u] + weight < dist[v]) {

                dist[v] = dist[u] + weight;
                parent[v] = u;

                pq.push({ dist[v], v });
            }
        }
    }

    if (dist[endId] == numeric_limits<double>::max()) {
        cout << "Путь не найден.\n";
        return;
    }

    vector<int> path;

    for (int v = endId; v != startId; v = parent[v]) {
        path.push_back(v);
    }

    path.push_back(startId);

    reverse(path.begin(), path.end());

    cout << "\n=== Кратчайший путь ===\n";

    for (int id : path) {
        cout << stations.at(id).getName()
            << " (ID: " << id << ") -> ";
    }

    cout << "Конец\n";

    cout << "Общая длина: " << dist[endId] << " км.\n";
}


void Network::calculateMaxFlow(int sourceId, int sinkId) const {
    if (stations.find(sourceId) == stations.end() ||
        stations.find(sinkId) == stations.end()) {

        cout << "Ошибка! КС не найдена.\n";
        return;
    }

    if (sourceId == sinkId) {
        cout << "Источник и сток должны быть разными КС.\n";
        return;
    }

    unordered_map<int, unordered_map<int, long long>> capacity;
    for (const auto& outEdge : graph) {
        int u = outEdge.first;
        for (const auto& edge : outEdge.second) {
            int v = edge.first;
            int pipeId = edge.second;
            if (pipes.find(pipeId) != pipes.end()) {
                capacity[u][v] += pipes.at(pipeId).getCapacity();
            }
        }
    }

    unordered_map<int, int> parent;
    long long maxFlow = 0;

    while (true) {
        queue<int> q;
        q.push(sourceId);
        parent.clear();
        parent[sourceId] = -1;

        while (!q.empty() && parent.find(sinkId) == parent.end()) {
            int u = q.front(); q.pop();
            for (const auto& capPair : capacity[u]) {
                int v = capPair.first;
                if (parent.find(v) == parent.end() && capacity[u][v] > 0) {
                    parent[v] = u;
                    q.push(v);
                }
            }
        }

        if (parent.find(sinkId) == parent.end()) break;

        long long pathFlow = numeric_limits<long long>::max();
        for (int v = sinkId; v != sourceId; v = parent[v]) {
            int u = parent[v];
            pathFlow = min(pathFlow, capacity[u][v]);
        }

        for (int v = sinkId; v != sourceId; v = parent[v]) {
            int u = parent[v];
            capacity[u][v] -= pathFlow;
            capacity[v][u] += pathFlow;
        }
        maxFlow += pathFlow;
    }
    cout << "Максимальный поток: " << maxFlow << "усл. ед.\n";
}