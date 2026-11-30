#include "Network.h"
#include "Utils.h"
#include <queue>
#include <vector>

using namespace std;

Network::Network(unordered_map<int, CompressorStation>& st, unordered_map<int, Pipe>& pi)
    : stations(st), pipes(pi) {
}

void Network::clear() { graph.clear(); }

void Network::connectStations() {
    if (stations.size() < 2) { cout << "Нужно минимум 2 КС.\n"; return; }

    int fromId = readInt("Введите ID КС (вход): ");
    int toId = readInt("Введите ID КС (выход): ");

    if (stations.find(fromId) == stations.end() || stations.find(toId) == stations.end()) {
        cout << "Ошибка! Неверный ID.\n"; return;
    }
    if (fromId == toId) { cout << "Нельзя соединить саму с собой.\n"; return; }
    if (graph[fromId].find(toId) != graph[fromId].end()) {
        cout << "Соединение уже существует!\n"; return;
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
    graph[fromId][toId] = { foundPipeId, pipes.at(foundPipeId).getLength() }; // Запись в граф
    cout << "Успешно соединено: " << fromId << " -> " << toId << "\n";
}

void Network::viewNetwork() const {
    if (graph.empty()) { cout << "Сеть пуста.\n"; return; }
    cout << "\n=== Текущая сеть ===\n";
    for (const auto& outEdge : graph) {
        int fromId = outEdge.first;
        for (const auto& inEdge : outEdge.second) {
            int toId = inEdge.first;
            int pipeId = inEdge.second.first;
            cout << "КС " << stations.at(fromId).getName() << " -> КС " << stations.at(toId).getName()
                << " (Труба ID: " << pipeId << ")\n";
        }
    }
}

void Network::manageNetwork() {
    if (graph.empty()) { cout << "Сеть пуста.\n"; return; }
    int fromId = readInt("Введите ID КС (вход): ");
    int toId = readInt("Введите ID КС (выход): ");

    auto& edges = graph[fromId];
    auto it = edges.find(toId);
    if (it != edges.end()) {
        int pipeId = it->second.first;
        if (pipes.find(pipeId) != pipes.end()) pipes.at(pipeId).setBusy(false);
        edges.erase(it);
        cout << "Соединение удалено.\n";
    }
    else {
        cout << "Соединения не существует.\n";
    }
}

void Network::topologicalSort() const {
    if (graph.empty()) {
        cout << "Сеть пуста.\n";
        return;
    }

    unordered_map<int, int> inDegree;
    for (const auto& pair : stations) {
        inDegree[pair.first] = 0;
    }

    for (const auto& outEdge : graph) {
        for (const auto& inEdge : outEdge.second) {
            int toId = inEdge.first;
            inDegree[toId]++; 
        }
    }

    queue<int> q;
    for (const auto& pair : inDegree) {
        if (pair.second == 0) {
            q.push(pair.first);
        }
    }

    vector<int> sortedOrder;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        sortedOrder.push_back(u);

        if (graph.find(u) != graph.end()) {
            for (const auto& inEdge : graph.at(u)) {
                int v = inEdge.first; 
                inDegree[v]--;
                if (inDegree[v] == 0) {
                    q.push(v);
                }
            }
        }
    }

    if (sortedOrder.size() != stations.size()) {
        cout << "Ошибка: В сети есть цикл! Сортировка невозможна.\n";
        return;
    }
    cout << "\n=== Топологический порядок ===\n";
    int step = 1;
    for (int id : sortedOrder) {
        cout << step++ << ". " << stations.at(id).getName() << " (ID: " << id << ")\n";
    }
}

void Network::saveToFile(ofstream& fout) const {
    fout << graph.size() << "\n";
    for (const auto& outEdge : graph) {
        fout << outEdge.first << " " << outEdge.second.size() << "\n";
        for (const auto& inEdge : outEdge.second) {
            fout << inEdge.first << " " << inEdge.second.first << "\n";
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
            if (pipes.find(pipeId) != pipes.end()) {
                graph[fromId][toId] = { pipeId, pipes.at(pipeId).getLength() };
            }
        }
    }
}