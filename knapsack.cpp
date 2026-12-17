#include "SmartCity.h"

#include <iostream>
#include <string>
#include <vector>

using namespace std;

KnapsackResult solveKnapsack(const vector<Order>& orders, int capacity) {
    int n = (int)orders.size();
    vector<vector<int> > dp(n + 1, vector<int>(capacity + 1, 0));

    for (int i = 1; i <= n; ++i) {
        int k = i - 1;
        for (int w = 0; w <= capacity; ++w) {
            dp[i][w] = dp[i - 1][w];
            if (orders[k].weight <= w) {
                int take = orders[k].profit
                         + dp[i - 1][w - orders[k].weight];
                if (take > dp[i][w])
                    dp[i][w] = take;
            }
        }
    }

    KnapsackResult result;
    result.totalWeight = 0;
    result.maximumProfit = dp[n][capacity];
    int remaining = capacity;

    for (int i = n; i > 0; --i) {
        if (dp[i][remaining] != dp[i - 1][remaining]) {
            int k = i - 1;
            result.selectedIndices.push_back(k);
            result.totalWeight += orders[k].weight;
            remaining -= orders[k].weight;
        }
    }

    return result;
}

void runKnapsackModule() {
    int n;
    int capacity;

    cout << "\n=== Vehicle Loading - 0/1 Knapsack ===\n";
    cout << "Enter number of orders and truck capacity: ";
    if (!(cin >> n >> capacity) || n < 0 || capacity < 0) {
        cout << "Invalid input.\n";
        return;
    }

    vector<Order> orders(n);
    cout << "Enter each order (ID weight profit):\n";
    for (int i = 0; i < n; ++i) {
        cout << "Order " << i + 1 << ": ";
        if (!(cin >> orders[i].id >> orders[i].weight >> orders[i].profit)
            || orders[i].weight <= 0 || orders[i].profit < 0) {
            cout << "Invalid order. Weight must be positive and profit non-negative.\n";
            return;
        }
    }

    KnapsackResult result = solveKnapsack(orders, capacity);

    cout << "\nSelected orders: ";
    if (result.selectedIndices.empty()) {
        cout << "None";
    } else {
        for (int i = (int)result.selectedIndices.size() - 1; i >= 0; --i) {
            if (i != (int)result.selectedIndices.size() - 1)
                cout << " ";
            cout << orders[result.selectedIndices[i]].id;
        }
    }
    cout << "\nTotal weight: " << result.totalWeight;
    cout << "\nMaximum profit: " << result.maximumProfit << "\n";
}
