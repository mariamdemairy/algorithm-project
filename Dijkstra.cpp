#include <iostream>
#include <vector>
#include <queue>
#include <functional>
#include <algorithm>
#include <climits>
#include <string>
#include <map>
using namespace std;

void dijkstra(const vector<vector<pair<int,int> > >& adj, int source,vector<int>& dist, vector<int>& parent) {
    int n = (int)adj.size();
    dist.assign(n, INT_MAX);
    parent.assign(n, -1);
    dist[source] = 0;

    priority_queue< pair<int,int>,vector<pair<int,int> >,greater<pair<int,int> > > pq;
    pq.push(make_pair(0, source));

    while (!pq.empty()) {
        int d = pq.top().first;
        int u = pq.top().second;
        pq.pop();

        if (d != dist[u]) continue;
        for (int j = 0; j < (int)adj[u].size(); j++) {
            int v = adj[u][j].first;
            int w = adj[u][j].second;
            if (w <= INT_MAX - dist[u] && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
                pq.push(make_pair(dist[v], v));
            }
        }
    }
}
 
vector<int> buildPath(const vector<int>& dist, const vector<int>& parent, int target) {
    vector<int> path;
    if (dist[target] == INT_MAX) return path;  
    for (int v = target; v != -1; v = parent[v])
        path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

void runDijkstraModule() {
    int n, m;
    cout << "Enter number of locations and roads: ";
    if (!(cin >> n >> m) || n <= 0 || m < 0) {
        cout << "Invalid input.\n";
        return;
    }

    vector<string> names(n);
    map<string, int> id;
    cout << "Enter " << n << " location names: ";
    for (int i = 0; i < n; i++) {
        cin >> names[i];
        id[names[i]] = i;
    }

    vector<vector<pair<int,int> > > adj(n);
    cout << "Enter " << m << " roads (from to cost):\n";
    for (int i = 0; i < m; i++) {
        string a, b;
        int c;
        cin >> a >> b >> c;
        if (!id.count(a) || !id.count(b) || c < 0) {
            cout << "Invalid road (unknown location or negative cost).\n";
            return;
        }
 
        adj[id[a]].push_back(make_pair(id[b], c));
        adj[id[b]].push_back(make_pair(id[a], c));
    }

    string ws, ds;
    cout << "Enter warehouse and destination: ";
    cin >> ws >> ds;
    if (!id.count(ws) || !id.count(ds)) {
        cout << "Unknown warehouse or destination.\n";
        return;
    }
    int source = id[ws];
    int target = id[ds];

    vector<int> dist, parent;
    dijkstra(adj, source, dist, parent);

    cout << "\nDijkstra from " << ws << ":\n";
    for (int v = 0; v < n; v++) {
        cout << names[v] << ": ";
        if (dist[v] == INT_MAX) cout << "INF";
        else cout << dist[v];
        cout << (v + 1 < n ? " " : "\n");
    }

    vector<int> path = buildPath(dist, parent, target);
    cout << "Path to " << ds << ": ";
    if (path.empty()) {
        cout << "No path\n";
    } else {
        for (int i = 0; i < (int)path.size(); i++) {
            if (i) cout << " -> ";
            cout << names[path[i]];
        }
        cout << "\nTotal cost: " << dist[target] << "\n";
    }
}

int main() {
    runDijkstraModule();
    return 0;
}