#ifndef SMART_CITY_H
#define SMART_CITY_H

#include <string>
#include <vector>

void runDijkstraModule();
void runFloydWarshallModule();
void runKruskalModule();
void runKahnModule();
void runKnapsackModule();

struct Order {
    std::string id;
    int weight;
    int profit;
};

struct KnapsackResult {
    std::vector<int> selectedIndices;
    int totalWeight;
    int maximumProfit;
};

KnapsackResult solveKnapsack(const std::vector<Order>& orders, int capacity);

#endif
