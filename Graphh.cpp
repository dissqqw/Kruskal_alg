#include "Graphh.h"
#include "DisjointSet.h"

using namespace std;

Graph::Graph(const vector<string>& vertices) : vertices(vertices) {
    adjList.resize(vertices.size());
    adjMatrix.resize(vertices.size(), vector<int>(vertices.size(), 0));
}

int Graph::getVertexIndex(const string& vertex) {
    for (size_t i = 0; i < vertices.size(); ++i) {
        if (vertices[i] == vertex) {
            return i;
        }
    }
    return -1;
}

void Graph::addEdge(const string& u, const string& v, int weight) {
    int uIndex = getVertexIndex(u);
    int vIndex = getVertexIndex(v);
    adjList[uIndex].push_back({ vIndex, weight });
    adjList[vIndex].push_back({ uIndex, weight });
    adjMatrix[uIndex][vIndex] = weight;
    adjMatrix[vIndex][uIndex] = weight;
    edges.push_back({ u, v, weight });
}

void Graph::removeEdge(const string& u, const string& v) {
    int uIndex = getVertexIndex(u);
    int vIndex = getVertexIndex(v);
    adjList[uIndex].erase(remove_if(adjList[uIndex].begin(), adjList[uIndex].end(),
        [vIndex](const pair<int, int>& edge) { return edge.first == vIndex; }),
        adjList[uIndex].end());
    adjList[vIndex].erase(remove_if(adjList[vIndex].begin(), adjList[vIndex].end(),
        [uIndex](const pair<int, int>& edge) { return edge.first == uIndex; }),
        adjList[vIndex].end());
    adjMatrix[uIndex][vIndex] = 0;
    adjMatrix[vIndex][uIndex] = 0;
    edges.erase(remove_if(edges.begin(), edges.end(),
        [u, v](const Edge& edge) { return (edge.u == u && edge.v == v) || (edge.u == v && edge.v == u); }),
        edges.end());
}

void Graph::dfsUtil(int u, vector<bool>& visited) {
    visited[u] = true;
    cout << vertices[u] << " ";

    for (const auto& edge : adjList[u]) {
        int v = edge.first;
        if (!visited[v]) {
            dfsUtil(v, visited);
        }
    }
}

void Graph::dfs(const string& start) {
    vector<bool> visited(vertices.size(), false);
    dfsUtil(getVertexIndex(start), visited);
    cout << endl;
}

void Graph::bfs(const string& start) {
    vector<bool> visited(vertices.size(), false);
    queue<int> q;
    q.push(getVertexIndex(start));
    visited[getVertexIndex(start)] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        cout << vertices[u] << " ";

        for (const auto& edge : adjList[u]) {
            int v = edge.first;
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    cout << endl;
}

bool Graph::compareEdges(const Edge& a, const Edge& b) {
    return a.weight < b.weight;
}

void Graph::merge(vector<Edge>& edges, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;

    vector<Edge> L(n1);
    vector<Edge> R(n2);

    for (int i = 0; i < n1; i++)
        L[i] = edges[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = edges[mid + 1 + j];

    int i = 0, j = 0, k = left;
    while (i < n1 && j < n2) {
        if (L[i].weight <= R[j].weight) {
            edges[k] = L[i];
            i++;
        }
        else {
            edges[k] = R[j];
            j++;
        }
        k++;
    }

    while (i < n1) {
        edges[k] = L[i];
        i++;
        k++;
    }

    while (j < n2) {
        edges[k] = R[j];
        j++;
        k++;
    }
}

void Graph::mergeSort(vector<Edge>& edges, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(edges, left, mid);
        mergeSort(edges, mid + 1, right);
        merge(edges, left, mid, right);
    }
}

vector<Graph::Edge> Graph::kruskal() {
    DisjointSet dsu(vertices);
    mergeSort(edges, 0, edges.size() - 1);
    vector<Edge> mst;

    for (const auto& edge : edges) {
        if (dsu.find(edge.u) != dsu.find(edge.v)) {
            dsu.unionSets(edge.u, edge.v);
            mst.push_back(edge);
        }
    }

    return mst;
}
