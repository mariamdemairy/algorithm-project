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
