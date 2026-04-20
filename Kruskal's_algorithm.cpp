#include <iostream>
#include <fstream>
#include <sstream>
#include "Graphh.h"

using namespace std;

int main() {
    ifstream inputFile("input.txt");
    if (!inputFile.is_open()) {
        cerr << "Error opening file" << endl;
        return 1;
    }

    string line;
    getline(inputFile, line);
    istringstream iss(line);
    vector<string> vertices;
    string vertex;
    while (iss >> vertex) {
        vertices.push_back(vertex);
    }

    Graph graph(vertices);

    for (size_t i = 0; i < vertices.size(); ++i) {
        getline(inputFile, line);
        istringstream iss(line);
        for (size_t j = 0; j < vertices.size(); ++j) {
            int weight;
            iss >> weight;
            if (weight > 0) {
                graph.addEdge(vertices[i], vertices[j], weight);
            }
        }
    }

    cout << "DFS: ";
    graph.dfs(vertices[0]);

    cout << "BFS: ";
    graph.bfs(vertices[0]);

    vector<Graph::Edge> mst = graph.kruskal();

    cout << "MST edges:\n";
    int totalWeight = 0;
    for (const auto& edge : mst) {
        totalWeight += edge.weight;
        cout << edge.u << " - " << edge.v << " : " << edge.weight << endl;
    }
    cout << "Total weight: " << totalWeight << endl;

    return 0;
}