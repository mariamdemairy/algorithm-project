#include "SmartCity.h"

#include <cassert>
#include <iostream>
#include <vector>

using namespace std;

void test(const char* name,
          const vector<Order>& orders,
          int capacity,
          int expectedWeight,
          int expectedProfit) {
    KnapsackResult result = solveKnapsack(orders, capacity);
    assert(result.totalWeight == expectedWeight);
    assert(result.maximumProfit == expectedProfit);
    cout << "PASS: " << name << " - weight " << result.totalWeight
         << ", profit " << result.maximumProfit << "\n";
}

int main() {
    vector<Order> sample;
    sample.push_back({"A", 3, 5});
    sample.push_back({"B", 2, 3});
    sample.push_back({"C", 4, 7});
    test("Assignment sample", sample, 5, 5, 8);

    vector<Order> noFit;
    noFit.push_back({"A", 3, 9});
    noFit.push_back({"B", 4, 10});
    test("No order fits - edge case", noFit, 2, 0, 0);

    vector<Order> original;
    original.push_back({"X", 2, 6});
    original.push_back({"Y", 3, 8});
    original.push_back({"Z", 5, 12});
    test("Original combination case", original, 5, 5, 14);

    return 0;
}
