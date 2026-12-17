#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;
const long long INF = 1000000000000000LL;

    void displayMatrix(vector<vector<long long>>& dist,vector<string>& vertex) {
        int numOfVertices = vertex.size();

        cout << "\nFloyd-Warshall Matrix:\n\n";

        cout << setw(10) << "";

        for (int i = 0; i < numOfVertices; i++) {
            cout << setw(10) << vertex[i];
        }
        cout << "\n";

        for (int i = 0; i < numOfVertices; i++) {

            cout << setw(10) << vertex[i];

            for (int j = 0; j < numOfVertices; j++) {

                if (dist[i][j] == INF) {
                    cout << setw(10) << "INF";
                }
                else {
                    cout << setw(10) << dist[i][j];
                }
            }
            cout << "\n";
        }
    }



void runFloydWarshall(vector<vector<long long>> dist, vector<string>& vertices) {

    int numOfVertices = vertices.size();

    for (int k = 0; k < numOfVertices; k++) {

        for (int i = 0; i < numOfVertices; i++) {

            for (int j = 0; j < numOfVertices; j++) {

                if (dist[i][k] != INF &&
                    dist[k][j] != INF) {

                    long long newDistance =
                        dist[i][k] + dist[k][j];

                    if (newDistance < dist[i][j]) {

                        dist[i][j] = newDistance;
                    }
                }
            }
        }
    }

    displayMatrix(dist, vertices);
}


void runFloydWarshallModule() {
    int numOfVertices;
    int numOfRoads;

    cout << "========== Floyd-Warshall Algorithm ==========\n";

    cout << "Enter number of locations: ";
    cin >> numOfVertices;

    if (numOfVertices <= 0) {
        cout << "Invalid number of locations.\n";
        return;
    }

    vector<string> vertices(numOfVertices);

    cout << "\nEnter the names of the locations:\n";

    for (int i = 0; i < numOfVertices; i++) {
        cin >> vertices[i];
    }

    vector<vector<long long>> dist(numOfVertices,vector<long long>(numOfVertices, INF));

    for (int i = 0; i < numOfVertices; i++) {
        dist[i][i] = 0;
    }

    cout << "\nEnter number of roads: ";
    cin >> numOfRoads;

    if (numOfRoads < 0) {
        cout << "Invalid number of roads.\n";
        return;
    }

    cout << "\nEnter each road as: Location1 Location2 Cost\n";

    for (int i = 0; i < numOfRoads; i++) {

        string from, to;
        long long cost;

        cout << "Road " << i + 1 << ": ";
        cin >> from >> to >> cost;

        if (cost < 0) {
            cout << "Invalid road cost. Costs must be non-negative.\n";
            return;
        }

        int fromIndex = -1;
        int toIndex = -1;

        for (int j = 0; j < numOfVertices; j++) {
            if (vertices[j] == from) {
                fromIndex = j;
            }

            if (vertices[j] == to) {
                toIndex = j;
            }
        }

        if (fromIndex == -1 || toIndex == -1) {
            cout << "Invalid location name.\n";
            return;
        }

        dist[fromIndex][toIndex] = cost;
        dist[toIndex][fromIndex] = cost;
    }

    runFloydWarshall(dist, vertices);
}
