#include "DisjointSet.h"

using namespace std;

DisjointSet::DisjointSet(const vector<string>& vertices) {
    for (const auto& vertex : vertices) {
        parent[vertex] = vertex;
        rank[vertex] = 0;
    }
}

string DisjointSet::find(const string& u) {
    if (parent[u] != u) {
        parent[u] = find(parent[u]);
    }
    return parent[u];
}

void DisjointSet::unionSets(const string& u, const string& v) {
    string rootU = find(u);
    string rootV = find(v);

    if (rootU != rootV) {
        if (rank[rootU] > rank[rootV]) {
            parent[rootV] = rootU;
        }
        else if (rank[rootU] < rank[rootV]) {
            parent[rootU] = rootV;
        }
        else {
            parent[rootV] = rootU;
            rank[rootU]++;
        }
    }
}
