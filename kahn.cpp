#include <iostream>
#include <vector>
#include <queue>
#include <string>
#include <map>

using namespace std;

vector<int> kahn(int V, const vector<vector<int> >& adj) {
    vector<int> indegree(V, 0);

    for (int u = 0; u < V; ++u)
        for (int v : adj[u])
            ++indegree[v];
    queue<int> q;
    for (int u = 0; u < V; ++u)
        if (indegree[u] == 0)
            q.push(u);

    vector<int> order;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        order.push_back(u);
        for (int v : adj[u]) {
            --indegree[v];

            if (indegree[v] == 0)
                q.push(v);
        }
    }
    if ((int)order.size() != V)
        return {};
    return order;
}


void runKahnModule() {
    int V, E;
    cout<<"Enter number of tasks: ";
    cin>> V;
    cout << "Enter number of dependencies: ";
    cin >>E;

    if (V<= 0 ||E < 0) {
        cout<< "Invalid input!" << endl;
        return;
    }

    vector<string> taskNames(V);
    map<string, int> taskId;
    cout<< "Enter task names:" <<endl;

    for (int i = 0; i < V; ++i) {
        cin >> taskNames[i];
        if (taskId.find(taskNames[i]) != taskId.end()) {
            cout << "Duplicate task name!" << endl;
            return;
        }
        taskId[taskNames[i]] = i;
    }
    vector<vector<int> > adj(V);
    cout << "Enter dependencies (U V means U must finish before V):" << endl;

    for (int i = 0; i < E; ++i) {
        string u, v;
        cout << "Dependency " << i + 1 << ": ";
        cin >> u >> v;

        if (taskId.find(u) ==taskId.end() ||
            taskId.find(v) == taskId.end()) {
            cout << "Invalid task name!" << endl;
            return;
        }
        adj[taskId[u]].push_back(taskId[v]);
    }

    vector<int> ans = kahn(V, adj);

    if ((int)ans.size() != V) {
        cout << "\nCycle detected." << endl;
        cout << "No valid execution order exists." << endl;
    }
    else {
        cout << "\nValid execution order:"<< endl;
        for (int i = 0; i < V; ++i) {
            cout << taskNames[ans[i]];
            if (i != V - 1)
                cout << " -> ";
        }
        cout <<endl;
    }

    return;
}
