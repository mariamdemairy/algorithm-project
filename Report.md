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
2. Sort all edges in ascending order based on their installation costs.
3. Initialize a Disjoint Set Union (DSU) data structure, where each location initially belongs to a separate set.
4. Process the sorted edges one by one.
5. Check whether the endpoints of each edge belong to different sets.
6. If they belong to different sets, select the edge and merge the two sets.
7. If they belong to the same set, reject the edge because adding it would create a cycle.
8. Continue until exactly `V - 1` edges have been selected, where `V` is the number of locations.
9. Display the selected MST edges and calculate the total installation cost.

If fewer than `V - 1` edges are selected after processing all available edges, the graph is disconnected, and no spanning tree exists.

### 3. Graph Representation and Data Structures

The implementation uses the following data structures:

- **Edge Structure:** Stores the two endpoints of a communication link and its installation cost.
- **Vector:** Stores location names, candidate edges, and selected MST edges.
- **Unordered Map:** Maps location names to integer indices for efficient vertex lookup.
- **Disjoint Set Union (DSU):** Maintains connected components and efficiently detects cycles.

The DSU implementation uses two optimization techniques:

- **Path Compression:** Makes future Find operations faster by connecting visited vertices directly to their representative.
- **Union by Rank:** Merges the smaller-rank tree under the larger-rank tree to keep the DSU structure balanced.

These techniques make cycle detection and set merging very efficient.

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

1. **Graph Input and Initialization:** `O(V + E)` average, including location mapping.
2. **Sorting Edges:** `O(E log E)`, because all edges must be sorted by installation cost.
3. **DSU Operations:** `O(E α(V))`, where `α(V)` is the inverse Ackermann function, which grows extremely slowly.
4. **Constructing and Displaying the MST:** `O(V)`.

Therefore, the overall time complexity is:

**`O(V + E log E + E α(V))`**

This is commonly simplified to:

**`O(E log E)`**

The space complexity is:

**`O(V + E)`**

This is because the implementation stores the vertices, edges, DSU arrays, and selected MST edges.

### 6. Testing and Results

The implementation was tested using three different test cases to verify its correctness.

#### Test Case 1: Original Sample – Connected Graph

**Input:**

```text
4 5
W A B C
W A 4
W B 2
A B 1
A C 5
B C 3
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

**Input:**

```text
4 2
W A B C
W A 2
B C 3
```

**Expected Output:**

```text
No spanning tree exists.
The network is disconnected.
```

**Purpose:** Verifies that the program detects a disconnected graph. The locations form two separate connected components, and no spanning tree can connect all four locations.

#### Test Case 3: Graph Containing Cycles

**Input:**

```text
5 7
A B C D E
A B 4
A C 2
B C 1
B D 5
C D 8
C E 10
D E 2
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
