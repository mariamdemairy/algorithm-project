#include "SmartCity.h"

#include <iostream>
#include <limits>

using namespace std;

int main() {
    while (true) {
        cout << "\n========================================\n";
        cout << " Smart City Delivery System\n";
        cout << "========================================\n";
        cout << "1. Shortest Paths - Dijkstra\n";
        cout << "2. Shortest Paths - Floyd-Warshall\n";
        cout << "3. Minimum-Cost Infrastructure - Kruskal\n";
        cout << "4. Task Scheduling - Kahn\n";
        cout << "5. Vehicle Loading - 0/1 Knapsack\n";
        cout << "0. Exit\n";
        cout << "Select a module: ";

        int choice;
        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid choice.\n";
            continue;
        }

        switch (choice) {
            case 1: runDijkstraModule(); break;
            case 2: runFloydWarshallModule(); break;
            case 3: runKruskalModule(); break;
            case 4: runKahnModule(); break;
            case 5: runKnapsackModule(); break;
            case 0:
                cout << "Goodbye.\n";
                return 0;
            default:
                cout << "Invalid choice.\n";
        }
    }
}
