# SCS315 Smart City Delivery System

## Report Introduction

This report documents the C++ implementation of the Smart City Delivery System assignment for SCS315, Algorithms Analysis and Design. The application models a delivery company as a collection of graph and optimization problems. It provides a console menu for shortest-path routing, minimum-cost infrastructure, task scheduling, and vehicle loading.

The project uses:

- **Shortest paths:** Dijkstra's algorithm and Floyd–Warshall.
- **Minimum-cost infrastructure:** Kruskal's algorithm with a Disjoint Set Union.
- **Task scheduling:** Kahn's algorithm for topological sorting and cycle detection.
- **Vehicle loading:** 0/1 Knapsack using dynamic programming.

The implementation follows C++11 or later. Inputs are accepted interactively, and the assignment sample cases, edge cases, and original test cases are included in this report. The shortest-path, infrastructure, and scheduling modules are designed to be selected through the integrated menu. Hussein is responsible for the 0/1 Knapsack module, its integration, testing, and report sections.

## Compilation and Running Instructions

Open a terminal in the project directory and compile all integrated modules with:

```bash
g++ -std=c++11 main.cpp Dijkstra.cpp floydWarshall.cpp Kruskal.cpp kahn.cpp knapsack.cpp -o SmartCity.exe
```

Run the program:

```bash
SmartCity.exe
```

On Windows PowerShell, run `.\SmartCity.exe`. The menu offers five choices:

```text
1. Shortest Paths - Dijkstra
2. Shortest Paths - Floyd-Warshall
3. Minimum-Cost Infrastructure - Kruskal
4. Task Scheduling - Kahn
5. Vehicle Loading - 0/1 Knapsack
0. Exit
```

For a knapsack-only test build:

```bash
g++ -std=c++11 knapsack_test.cpp knapsack.cpp -o knapsack_test.exe
.\knapsack_test.exe
```

## Shortest Paths – Dijkstra
 
**Module:** Shortest Paths (Part 1)  
**Algorithm:** Dijkstra's Algorithm (binary min-heap)  
**Contributor:** Jumana
 
### 1. Problem Description and Representation
 
The Shortest Paths problem aims to find the cheapest route from a selected warehouse to every other location in the Smart City Delivery System, and to display the route to a selected destination.
 
The city is modeled as an **undirected weighted graph**:
- Each vertex represents a location.
- Each edge represents a road between two locations.
- Each edge weight represents the non-negative travel cost of that road.
 
The graph is stored as an **adjacency list**, `vector<vector<pair<int,int> > > adj`, where `adj[u]` holds `(neighbor, cost)` pairs. Because roads are undirected, each road is inserted twice, once for each direction. Location names are mapped to integer indices with a `map<string,int>`. An adjacency list needs `O(V + E)` space and suits sparse road networks.
 
Two arrays are used:
- `dist[]` stores the cheapest known cost from the warehouse. `INT_MAX` represents `INF` (unreachable).
- `parent[]` stores the previous location on the best known path (`-1` means none).
 
The program reads the number of locations and roads, the location names, the roads (`from to cost`), and finally the warehouse and the destination. It rejects unknown location names and negative costs.
 
### 2. Algorithm: Dijkstra
 
Dijkstra's algorithm finds the cheapest route from one source to all other locations when all edge costs are non-negative. Our implementation uses a binary min-heap (`priority_queue` with `greater<pair<int,int> >`) that stores `(distance, vertex)` pairs.
 
The algorithm follows these steps:
 
1. Set `dist[source] = 0` and all other distances to `INF`. Push `(0, source)` into the heap.
2. Pop the entry with the smallest distance `(d, u)`.
3. If `d != dist[u]`, the entry is outdated, so skip it (**lazy update**).
4. For every road `u -> v` with cost `w`, apply **relaxation**: if `dist[u] + w < dist[v]`, set `dist[v] = dist[u] + w`, set `parent[v] = u`, and push `(dist[v], v)`. The check `w <= INT_MAX - dist[u]` prevents integer overflow.
5. Repeat until the heap is empty.
 
**Path reconstruction:** if `dist[destination]` is `INF`, the program prints `No path`. Otherwise, it follows `parent[]` from the destination back to the warehouse and reverses the sequence.
 
The algorithm is greedy. When a non-outdated entry is popped, its distance is final, because no negative edge can make it shorter. For this reason, negative costs are rejected. A standard priority queue cannot update existing entries, so improved distances are pushed again and the old entries are skipped when popped.
 
### 3. Complexity Analysis
 
Let `V` be the number of locations and `E` the number of roads.
 
| Version | Time | Space |
|---|---|---|
| Array with linear minimum scan | `O(V² + E)` | `O(V + E)` |
| **Binary min-heap (our implementation)** | **`O((V + E) log V)`** | **`O(V + E)`** |
 
Each successful relaxation pushes at most one heap entry, so the heap holds at most `O(E)` entries, and each push or pop costs `O(log V)`. The adjacency list takes `O(V + E)` space, and the `dist` and `parent` arrays take `O(V)`. Path reconstruction takes `O(V)`.
 
### 4. Testing and Results
 
The Dijkstra implementation was tested using four test cases. The program was compiled with `g++ -std=c++11` and the input prompts are omitted from the actual outputs below.
 
#### Test Case 1: Assignment Sample – Connected Graph
 
**Input:**
 
```text
4 5
W A B C
W A 2
W B 6
A B 1
A C 7
B C 3
W C
```
 
**Expected Output:**
 
```text
Dijkstra from W:
W: 0 A: 2 B: 3 C: 6
Path to C: W -> A -> B -> C
Total cost: 6
```
 
**Actual Output:**
 
```text
Dijkstra from W:
W: 0 A: 2 B: 3 C: 6
Path to C: W -> A -> B -> C
Total cost: 6
```
 
**Purpose:** Verifies the main behavior. The direct road W–B costs `6`, but the route through A costs `2 + 1 = 3`, so the algorithm finds the cheaper indirect path.
 
#### Test Case 2: Unreachable Destination (Edge Case)
 
**Input:**
 
```text
3 1
W A B
W A 4
W B
```
 
**Expected Output:**
 
```text
Dijkstra from W:
W: 0 A: 4 B: INF
Path to B: No path
```
 
**Actual Output:**
 
```text
Dijkstra from W:
W: 0 A: 4 B: INF
Path to B: No path
```
 
**Purpose:** Verifies `INF` handling. Location B has no road, so its distance stays `INF` and no path is printed.
 
#### Test Case 3: One Location, Source Equals Destination (Edge Case)
 
**Input:**
 
```text
1 0
W
W W
```
 
**Expected Output:**
 
```text
Dijkstra from W:
W: 0
Path to W: W
Total cost: 0
```
 
**Actual Output:**
 
```text
Dijkstra from W:
W: 0
Path to W: W
Total cost: 0
```
 
**Purpose:** Verifies the smallest possible graph (one location, no roads) and a path of length zero.
 
#### Test Case 4: Original Graph with Competing Routes
 
**Input:**
 
```text
6 8
Hub Mall Port Park School Clinic
Hub Mall 4
Hub Port 2
Port Mall 1
Mall Park 5
Port School 8
Park School 3
School Clinic 1
Park Clinic 6
Hub Clinic
```
 
**Expected Output (calculated by hand):**
 
```text
Dijkstra from Hub:
Hub: 0 Mall: 3 Port: 2 Park: 8 School: 10 Clinic: 11
Path to Clinic: Hub -> Port -> School -> Clinic
Total cost: 11
```
 
**Actual Output:**
 
```text
Dijkstra from Hub:
Hub: 0 Mall: 3 Port: 2 Park: 8 School: 10 Clinic: 11
Path to Clinic: Hub -> Port -> School -> Clinic
Total cost: 11
```
 
**Purpose:** Verifies relaxation on a larger graph. Mall improves from `4` to `3` through Port, School is `min(2 + 8, 8 + 3) = 10`, and Clinic is `min(10 + 1, 8 + 6) = 11`.
 
All four tests produced the expected output.
 
### 5. When Dijkstra Is Appropriate
 
Dijkstra is appropriate when we need the cheapest routes from **one warehouse** to many destinations and all road costs are non-negative, especially on sparse road networks. When routes between **all pairs** of locations are needed on a small or dense graph, Floyd–Warshall (Part 2) is the better choice.
 
----
## Shortest Paths – Floyd–Warshall

**Module:** Shortest Paths (Part 2)  
**Algorithm:** Floyd–Warshall Algorithm  
**Contributor:** Nada

### 1. Problem Description and Representation

The Shortest Paths problem aims to find the minimum travel cost between locations in the Smart City Delivery System.
- Each vertex represents a location.
- Each edge represents a road connecting two locations.
- Each edge weight represents the travel cost of that road.

We use a **two-dimensional distance matrix** to represent the graph:

- If two locations are directly connected, the matrix stores the road cost.
- If there is no direct connection, the matrix stores `INF` (infinity).
- The diagonal elements are initialized to `0` because the distance from a location to itself is zero.

The program reads the number of locations, their names, the number of roads, and the road information from the user.

### 2. Algorithm: Floyd–Warshall

We chose Floyd–Warshall because it finds the shortest distances between **all pairs of locations**. It checks whether passing through an intermediate location gives a shorter path.

The algorithm uses three nested loops:

1. **k:** Represents the intermediate location.
2. **i:** Represents the starting location.
3. **j:** Represents the destination location.

For each pair of locations, the algorithm calculates:

`New Distance = Distance(i, k) + Distance(k, j)`

If the new distance is smaller than the current distance, the algorithm updates the distance matrix.

After all iterations, the matrix contains the shortest distances between every pair of reachable locations. Unreachable locations remain marked as `INF`.

### 4. Complexity Analysis

- `V` be the number of vertices (locations).

**Time Complexity:**

`O(V³)`

Floyd–Warshall uses three nested loops, and each loop visits all vertices. Therefore, the total number of operations is proportional to `V × V × V`.

**Space Complexity:**

`O(V²)`

The algorithm uses a two-dimensional matrix to store the distances between all pairs of vertices. The matrix contains `V × V` elements.

### 5. Testing and Results

The Floyd–Warshall implementation was tested using three different test cases to verify its correctness.

#### Test Case 1: Assignment Sample – Connected Graph

**Input:**

```text
4
W A B C
5
W A 2
W B 6
A B 1
A C 7
B C 3
```

**Expected Output:**

```text
Floyd-Warshall Matrix:

         W         A         B         C
W        0         2         3         6
A        2         0         1         4
B        3         1         0         3
C        6         4         3         0
```

**Purpose:**

Verifies that the algorithm finds shorter paths through intermediate locations. For example, the shortest distance from W to B is `3` through A instead of the direct cost `6`.

#### Test Case 2: Disconnected Graph (Edge Case)

**Input:**

```text
3
W A B
1
W A 4
```

**Expected Output:**

```text
Floyd-Warshall Matrix:

         W         A         B
W        0         4        INF
A        4         0        INF
B       INF       INF        0
```

**Purpose:**

Verifies that the algorithm handles disconnected locations correctly. Location B cannot be reached from W or A, so the corresponding distances remain `INF`.

#### Test Case 3: Original Connected Graph

**Input:**

```text
4
A B C D
4
A B 5
A C 10
B C 2
C D 3
```

**Expected Output:**

```text
Floyd-Warshall Matrix:

         A         B         C         D
A        0         5         7        10
B        5         0         2         5
C        7         2         0         3
D       10         5         3         0
```

**Purpose:**

Verifies that the algorithm correctly calculates shortest distances using multiple intermediate locations. For example, the shortest distance from A to D is `10`, through B and C.

### 6. Difference Between Dijkstra and Floyd–Warshall

Both Dijkstra and Floyd–Warshall are shortest-path algorithms, but they are used for different purposes.

**Dijkstra's Algorithm:**

Dijkstra finds the shortest paths from one starting location to all other reachable locations. It is appropriate when we need to find the shortest route from a specific starting point to other locations. It works with non-negative edge weights.

**Floyd–Warshall Algorithm:**

Floyd–Warshall finds the shortest distances between all pairs of locations. It is appropriate when we need to know the shortest distance between any two locations in the city. It can also handle negative edge weights.

----

## Minimum-Cost Infrastructure

**Module:** Minimum-Cost Infrastructure  
**Algorithm:** Kruskal's Algorithm  
**Contributor:** Nour

### 1. Problem Description and Representation

The Minimum-Cost Infrastructure problem aims to connect all locations in a communication network while minimizing the total installation cost.

The problem is modeled as an **undirected weighted graph**:
- Each vertex represents a location.
- Each edge represents a possible communication link between two locations.
- Each edge weight represents the installation cost of that link.

To solve this problem, Kruskal's Algorithm is used to find a **Minimum Spanning Tree (MST)**. An MST connects all vertices with the minimum possible total edge weight without creating cycles.

### 2. Algorithm: Kruskal's Algorithm

Kruskal's Algorithm is a greedy algorithm that constructs a Minimum Spanning Tree by selecting edges in ascending order of their weights.

The algorithm follows these steps:

1. Read the number of locations and candidate communication links.
2. Read the names of all locations and assign each location an integer index.
3. Store the location names in a vector and use an `unordered_map` to map each name to its corresponding index.
4. Read the connections and their installation costs.
5. Check whether the entered location names exist. If either location is invalid, display an error message and terminate the program.
6. Sort all edges in ascending order based on their installation costs.
7. Initialize a Disjoint Set Union (DSU) data structure, where each location initially belongs to a separate set.
8. Process the sorted edges one by one.
9. Use the `unite()` function to check whether the endpoints belong to different sets.
10. If they belong to different sets, select the edge, merge the two sets, and add its cost to the total installation cost.
11. If they belong to the same set, reject the edge because adding it would create a cycle.
12. Stop when exactly `V - 1` edges have been selected.
13. Display the selected MST edges and the total installation cost.

If fewer than `V - 1` edges are selected after processing all available edges, the graph is disconnected, and no spanning tree exists. The program displays an appropriate error message.

### 3. Graph Representation and Data Structures

The implementation uses the following data structures:

- **Edge Structure:** Stores the two endpoints of a communication link (`u`, `v`) and its installation cost (`cost`).
- **Vector:** Stores location names, candidate edges, and selected MST edges.
- **Unordered Map:** Maps location names to integer indices for efficient average-case lookup.
- **Disjoint Set Union (DSU):** Maintains connected components and efficiently detects cycles.

The DSU implementation uses **Path Compression** to optimize the Find operation.

**Path Compression:**

When searching for the representative of a set, the `find()` function recursively follows parent pointers until it reaches the root. During the return process, it updates the parent of each visited node directly to the root.

This reduces the depth of the DSU trees and makes future Find operations faster.

**Union Operation:**

The `unite()` function:
1. Finds the root of each endpoint.
2. Checks whether both endpoints already belong to the same set.
3. If their roots are equal, it returns `false`, indicating that adding the edge would create a cycle.
4. Otherwise, it makes the root of the second set a child of the root of the first set and returns `true`.

**Note:** The implementation uses Path Compression but does not implement Union by Rank or Union by Size.

### 4. Minimum Spanning Tree vs. Shortest-Path Tree

Although both structures are trees, they solve different problems.

| Minimum Spanning Tree (MST) | Shortest-Path Tree (SPT) |
|---|---|
| Connects all vertices with minimum total edge weight. | Finds minimum-cost paths from one source vertex to all other reachable vertices. |
| Does not require a starting vertex. | Requires a designated source vertex. |
| Minimizes the total cost of the entire tree. | Minimizes the distance from the source to each vertex. |
| Commonly constructed using Kruskal's or Prim's algorithm. | Commonly constructed using Dijkstra's algorithm for nonnegative edge weights. |

In this project, an MST is appropriate because the objective is to connect all company locations with the lowest possible total installation cost, rather than finding the shortest route from one particular location.

### 5. Complexity Analysis

Let:
- `V` be the number of vertices (locations).
- `E` be the number of edges (candidate communication links).

The time complexity consists of the following operations:

1. **Graph Input and Initialization:** `O(V + E)` average, including location mapping and edge storage.
2. **Sorting Edges:** `O(E log E)`, because all edges must be sorted by installation cost.
3. **DSU Operations:** `O(E log V)` amortized upper bound with Path Compression only.
4. **Constructing and Displaying the MST:** `O(V)`.

Therefore, a conservative overall time complexity is:

**`O(V + E log E + E log V)`**

For a simple graph, this is commonly simplified to:

**`O(V + E log E)`**

The space complexity is:

**`O(V + E)`**

This is because the implementation stores:
- `O(V)` space for location names, the location lookup map, and the DSU parent array.
- `O(E)` space for the candidate edges.
- `O(V)` space for the selected MST edges.

### 6. Testing and Results

The implementation was tested using three different test cases to verify its correctness. The following inputs show the interactive console prompts produced by the program, with the test values entered after each prompt.

#### Test Case 1: Original Sample – Connected Graph

**Input (Console Interaction):**

```text
Enter the number of locations: 4
Enter the number of connections: 5

Enter the names of the locations (separated by spaces): W A B C

Enter the connections (From To Cost):

Connection 1 (From To Cost): W A 4
Connection 2 (From To Cost): W B 2
Connection 3 (From To Cost): A B 1
Connection 4 (From To Cost): A C 5
Connection 5 (From To Cost): B C 3
```

**Expected Output:**

```text
Selected MST edges:
A - B : 1
W - B : 2
B - C : 3
Total installation cost: 6
```

**Purpose:** Verifies that the algorithm selects the minimum-cost edges that connect all four locations without creating cycles. The total installation cost is `1 + 2 + 3 = 6`.

#### Test Case 2: Disconnected Network

**Input (Console Interaction):**

```text
Enter the number of locations: 4
Enter the number of connections: 2

Enter the names of the locations (separated by spaces): W A B C

Enter the connections (From To Cost):

Connection 1 (From To Cost): W A 2
Connection 2 (From To Cost): B C 3
```

**Expected Output:**

```text
No spanning tree exists.
The network is disconnected.
```

**Purpose:** Verifies that the program detects a disconnected graph. The locations form two separate connected components, and no spanning tree can connect all four locations.

#### Test Case 3: Graph Containing Cycles

**Input (Console Interaction):**

```text
Enter the number of locations: 5
Enter the number of connections: 7

Enter the names of the locations (separated by spaces): A B C D E

Enter the connections (From To Cost):

Connection 1 (From To Cost): A B 4
Connection 2 (From To Cost): A C 2
Connection 3 (From To Cost): B C 1
Connection 4 (From To Cost): B D 5
Connection 5 (From To Cost): C D 8
Connection 6 (From To Cost): C E 10
Connection 7 (From To Cost): D E 2
```

**Expected Output:**

```text
Selected MST edges:
B - C : 1
A - C : 2
D - E : 2
B - D : 5
Total installation cost: 10
```

**Purpose:** Verifies that the algorithm rejects edges that would create cycles while still connecting all five locations. The resulting MST has a total installation cost of `1 + 2 + 2 + 5 = 10`.

**Note:** Edges with equal costs may be processed in a different order because the sorting comparator only compares edge costs. This does not affect the minimum total installation cost.

----

## Task Scheduling Using Topological Sorting

**Module:** Task Scheduling  
**Algorithm:** Kahn's Algorithm (BFS-based Topological Sorting)  
**Contributor:** Mariam Wael

### 1. Problem Description and Representation

The Smart City Delivery System includes tasks that must be completed in a specific order because some tasks depend on others. The scheduling module finds a valid execution order that respects every dependency.

Tasks and dependencies are represented as a **directed graph**:
- Each task is a vertex.
- Each dependency `U V` is a directed edge `U → V`, meaning task `U` must finish before task `V` starts.
- An **adjacency list** stores the outgoing edges of each task.
- An **indegree array** stores the number of unfinished prerequisites for each task.

Task names are mapped to integer vertex IDs so the graph can be processed efficiently. The program reads the task count, dependency count, task names, and dependency pairs from the user.

### 2. Algorithm: Kahn's Topological Sorting

Kahn's algorithm constructs a valid topological order using a FIFO queue:

1. Calculate the indegree of every vertex.
2. Add all vertices with indegree `0` to the queue because they have no prerequisites.
3. Remove the front vertex from the queue and append it to the execution order.
4. For each outgoing edge from that vertex, decrease the indegree of its neighbor by `1`.
5. Add any neighbor whose indegree becomes `0` to the queue.
6. Repeat until the queue becomes empty.

If every task is processed, the resulting list is a valid execution order. More than one valid order may exist when tasks are independent.

### 3. Cycle Detection

A directed cycle represents circular dependencies: each task in the cycle waits for another task in the same cycle. In this situation, no valid topological ordering exists.

After running Kahn's algorithm, the program compares the number of processed tasks with the total number of tasks (`V`):

- If `order.size() == V`, the graph has no directed cycle and the program displays the valid execution order.
- If `order.size() != V`, a cycle exists and the program displays **"Cycle detected. No valid execution order exists."**

The implementation also rejects duplicate task names and dependencies referring to unknown tasks.

### 4. Complexity Analysis

Let `V` be the number of tasks and `E` the number of dependencies.

| Operation | Complexity |
|---|---|
| Calculate indegrees | `O(V + E)` |
| Process tasks and dependency edges | `O(V + E)` |
| **Overall time** | **`O(V + E)`** |
| Adjacency-list graph storage | `O(V + E)` |
| Indegree array, queue, and output order | `O(V)` |
| **Overall graph-and-algorithm space** | **`O(V + E)`** |

The task-name lookup map requires additional `O(V)` storage. The stated algorithmic time complexity excludes parsing and map lookups for task names.

### 5. Test Cases

#### Test Case 1

**Input:**

```text
5
5
Confirm Pack Prepare Load Deliver
Confirm Pack
Confirm Prepare
Pack Load
Prepare Load
Load Deliver
```

**Expected output:**

```text
Valid execution order:
Confirm -> Pack -> Prepare -> Load -> Deliver
```

**Purpose:** Verifies that the order respects multiple prerequisites for `Load`.

#### Test Case 2 

**Input:**

```text
3
3
Pack Load Deliver
Pack Load
Load Deliver
Deliver Pack
```

**Expected output:**

```text
Cycle detected.
No valid execution order exists.
```

**Purpose:** Verifies that circular dependencies are detected and no invalid order is printed.

#### Test Case 3 

**Input:**

```text
4
0
A B C D
```

**Expected output:**

```text
Valid execution order:
A -> B -> C -> D
```

**Purpose:** Verifies that the scheduler handles a graph with no dependencies. All tasks can be performed independently; the FIFO queue produces their input order.

----

## Vehicle Loading – 0/1 Knapsack

**Module:** Vehicle Loading  
**Algorithm:** 0/1 Knapsack dynamic programming  
**Contributor:** Hussein

### 1. Problem Description and Representation

Each truck has an integer weight capacity, and each delivery order has an ID, positive integer weight, and non-negative integer profit. An order must be loaded completely or not loaded at all; partial loading is not allowed.

The module stores orders in a `vector<Order>`, where each `Order` contains:

- `id`: order identifier.
- `weight`: weight required by the truck.
- `profit`: profit earned if the complete order is loaded.

The program reads the number of orders and the truck capacity, followed by one `ID weight profit` record per order. Weight and profit are validated: weights must be positive and profits must be non-negative.

### 2. Dynamic-Programming State and Recurrence

The lecture's DP state is used:

```text
dp[i][w] = maximum profit using the first i orders with capacity w
```

For an item at index `k = i - 1`, the recurrence is:

- If `order[k].weight > w`, the order does not fit:

```text
dp[i][w] = dp[i - 1][w]
```

- Otherwise, compare skipping the order with taking it:

```text
dp[i][w] = max(dp[i - 1][w],
               order[k].profit + dp[i - 1][w - order[k].weight])
```

The base row and column contain zero because there is no profit if no orders or capacity are available.

After filling the table, reconstruction starts at `dp[n][capacity]`. If `dp[i][w] != dp[i - 1][w]`, order `i - 1` was taken, so the selected ID is recorded and the remaining capacity is reduced by its weight. Ties are not required to produce a unique set because multiple optimal combinations can exist.

### 3. Profit-to-Weight Ratio Is Not Always Optimal

A greedy profit-to-weight strategy is safe for fractional knapsack because an item can be divided. It is not safe for 0/1 Knapsack because an order cannot be divided. For the assignment sample, the ratios are:

```text
A: 5/3, B: 3/2, C: 7/4
```

Selecting C first leaves only 1 unit of capacity and obtains profit 7, while A and B fit exactly within capacity 5 and obtain profit 8. Therefore, a locally attractive ratio may block a better combination. The DP recurrence compares take and skip alternatives, allowing it to obtain the global optimum.

### 4. Complexity Analysis

Let `n` be the number of orders and `W` be the truck capacity.

| Operation | Time | Space |
|---|---|---|
| DP table construction | `O(nW)` | `O(nW)` |
| Solution reconstruction | `O(n)` | Uses the table |
| Overall module | `O(nW)` | `O(nW)` |

The table contains `(n + 1)(W + 1)` states. Every state performs a constant-time skip/take comparison. Reconstruction examines at most `n` orders.

### 5. Knapsack Test Cases

#### Test Case 1: Assignment Sample

**Input:**

```text
3 5
A 3 5
B 2 3
C 4 7
```

**Expected output:**

```text
Selected orders: A B
Total weight: 5
Maximum profit: 8
```

**Actual integrated-menu output:**

```text
Selected orders: A B
Total weight: 5
Maximum profit: 8
```

**Purpose:** Verifies the standard case and shows that dynamic programming beats a greedy ratio choice.

#### Test Case 2: No Order Fits (Edge Case)

**Input:**

```text
2 2
A 3 9
B 4 10
```

**Expected output:**

```text
Selected orders: None
Total weight: 0
Maximum profit: 0
```

**Actual integrated-menu output:**

```text
Selected orders: None
Total weight: 0
Maximum profit: 0
```

**Purpose:** Verifies the required edge behavior when every order exceeds the truck capacity.

#### Test Case 3: Original Combination Case

**Input:**

```text
3 5
X 2 6
Y 3 8
Z 5 12
```

**Expected output:**

```text
Selected orders: X Y
Total weight: 5
Maximum profit: 14
```

**Actual integrated-menu output:**

```text
Selected orders: X Y
Total weight: 5
Maximum profit: 14
```

**Purpose:** Provides an original test case that demonstrates a combination of two smaller orders is better than selecting the highest-value order alone.

The automated knapsack test target reports all three cases as `PASS`.

## Conclusion

The Smart City Delivery System was implemented as an interactive C++ console application with an integrated menu and four complete algorithm modules. The module representations, greedy and dynamic-programming choices, complexity analyses, sample cases, edge cases, and original tests are documented in this report.

The 0/1 Knapsack implementation uses the lecture recurrence and a two-dimensional DP table to find the maximum profit, then backtracks through the table to reconstruct selected orders. It handles no-order-fits cases without pretending that an order can be loaded. The ratio counterexample demonstrates why greedy selection is not always globally optimal for 0/1 constraints.
