#pragma once
#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

class DisjointSet {
public:
    DisjointSet(const vector<string>& vertices);
    std::string find(const string& u);
    void unionSets(const string& u, const string& v);

private:
    unordered_map<string, string> parent;
    unordered_map<string, int> rank;
};