#pragma once
#include <iostream>
#include <vector>
#include <string>
#include <queue>

using namespace std;

class Graph {
public:
    struct Edge {
        string u;
        string v;
        int weight;
    };

    Graph(const vector<string>& vertices);

    void addEdge(const string& u, const string& v, int weight);
    void removeEdge(const string& u, const string& v);
    void dfs(const string& start);
    void bfs(const string& start);
    vector<Edge> kruskal();

private:
    vector<string> vertices;
    vector<vector<pair<int, int>>> adjList;
    vector<vector<int>> adjMatrix;
    vector<Edge> edges;

    int getVertexIndex(const string& vertex);
    void dfsUtil(int u, vector<bool>& visited);

    static bool compareEdges(const Edge& a, const Edge& b);
    void merge(vector<Edge>& edges, int left, int mid, int right);
    void mergeSort(vector<Edge>& edges, int left, int right);
};