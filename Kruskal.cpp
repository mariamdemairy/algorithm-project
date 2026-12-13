#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <unordered_map>

using namespace std;

struct Edge {
    int u, v, cost;
};

class DSU {
    vector<int> parent;

public:
    DSU(int n) {
        parent.resize(n);

        for (int i = 0; i < n; i++)
            parent[i] = i;
    }

    int find(int x) {
        if (parent[x] == x)
            return x;

        return parent[x] = find(parent[x]);
    }

    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);

        if (rootX == rootY)
            return false;

        parent[rootY] = rootX;
        return true;
    }
};

bool compare(Edge a, Edge b) {
    return a.cost < b.cost;
}

int main() {
    int n, m;

    cout << "Enter the number of locations: ";
    cin >> n;

    cout << "Enter the number of connections: ";
    cin >> m;

    vector<string> locations(n);
    unordered_map<string, int> locationIndex;

    cout << "\nEnter the names of the locations:\n";

    for (int i = 0; i < n; i++) {
        cout << "Location " << i + 1 << ": ";
        cin >> locations[i];

        locationIndex[locations[i]] = i;
    }

    vector<Edge> edges;

    cout << "\nEnter the connections (From To Cost):\n";

    for (int i = 0; i < m; i++) {
        string from, to;
        int cost;

        cout << "\nConnection " << i + 1 << ":\n";

        cout << "Enter starting location: ";
        cin >> from;

        cout << "Enter destination location: ";
        cin >> to;

        cout << "Enter installation cost: ";
        cin >> cost;

        if (locationIndex.find(from) == locationIndex.end() ||
            locationIndex.find(to) == locationIndex.end()) {

            cout << "Invalid location name." << endl;
            return 0;
        }

        Edge e;
        e.u = locationIndex[from];
        e.v = locationIndex[to];
        e.cost = cost;

        edges.push_back(e);
    }

    sort(edges.begin(), edges.end(), compare);

    DSU dsu(n);
    vector<Edge> mst;
    int totalCost = 0;

    cout << "\nCalculating Minimum Spanning Tree...\n";

    for (int i = 0; i < edges.size(); i++) {

        if (dsu.unite(edges[i].u, edges[i].v)) {
            mst.push_back(edges[i]);
            totalCost += edges[i].cost;
        }

        if (mst.size() == n - 1)
            break;
    }

    if (mst.size() != n - 1) {
        cout << "\nNo spanning tree exists." << endl;
        cout << "The network is disconnected." << endl;
        return 0;
    }

    cout << "\nSelected MST edges:" << endl;

    for (int i = 0; i < mst.size(); i++) {
        cout << locations[mst[i].u] << " - "
             << locations[mst[i].v] << " : "
             << mst[i].cost << endl;
    }

    cout << "Total installation cost: " << totalCost << endl;

    return 0;
}

