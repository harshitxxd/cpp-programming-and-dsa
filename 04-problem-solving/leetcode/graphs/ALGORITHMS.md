# Graph Algorithm Guide

This folder contains implementations of common graph and grid-graph problems.
The examples use C++ adjacency lists, adjacency matrices, priority queues,
`std::queue`, recursion, DFS, and union-find data structures.

## 1. Bellman-Ford (`bellman_ford.cpp`)

**Problem:** Find the shortest distance from one source to every other vertex
in a weighted directed graph.

**Algorithm:**

1. Initialize every distance to `INT_MAX`, except the source distance as `0`.
2. Repeat vertex relaxations `V` times.
3. For every directed edge `u -> v` with weight `w`, update:
   `dist[v] = min(dist[v], dist[u] + w)`.

Bellman-Ford is useful for graphs that contain negative edge weights. The
implementation's `V` relaxation passes are sufficient for paths in graphs
without negative cycles.

- Graph representation: adjacency list of weighted edges
- Time: `O(V * E)`
- Auxiliary space: `O(V)`
- Limitation: this file does not include an explicit negative-cycle detection
  pass.

## 2. Dijkstra's Algorithm (`dijkstra_algorithm.cpp`)

**Problem:** Find shortest paths from a source in a graph with non-negative
edge weights.

**Algorithm:**

1. Initialize source distance to `0` and all other distances to `INT_MAX`.
2. Use a min-priority queue storing `{distance, vertex}`.
3. Pop the nearest unprocessed vertex.
4. Relax every outgoing edge. Push the neighbor again if its distance improves.
5. Repeat until the queue is empty.

The priority queue ensures that vertices are explored in increasing distance
order.

- Graph representation: adjacency list
- Time: `O((V + E) log V)`
- Auxiliary space: `O(V + E)` because the queue can contain multiple entries
  for a vertex
- Requirement: edge weights must be non-negative

## 3. Cheapest Flights Within K Stops (`cheapest_flights_within_k_stops.cpp`)

**Problem:** Find the cheapest route from `src` to `dst` with a limited number
of stops.

**Algorithm:**

1. Convert the flight list into an adjacency list.
2. Initialize the source cost to `0`.
3. Place a queue state containing city, route cost, and stop count.
4. For every outgoing flight:
   - calculate `newCost = cost + flightPrice`;
   - process it only if the stop limit allows it;
   - replace the destination cost if `newCost` is smaller;
   - enqueue the improved route.
5. Return the destination cost, or `-1` if it was never reached.

This is a queue-based relaxed shortest-path search. Unlike Dijkstra, it tracks
cost and stop count together because the number of stops affects whether a
route is valid.

- Graph representation: adjacency list
- Time: variable; generally `O(P * E)` where `P` is the number of queued route
  improvements
- Auxiliary space: `O(V + P)`
- Stop-count convention: the starting state is `-1`, so after the first
  flight the state is `0`; this allows at most `k + 1` flight edges for `k`
  intermediate stops. Correct constrained shortest-path search must also
  distinguish costs by city and number of edges/stops. A single `dist[city]`
  can discard a more expensive route that uses fewer stops and is needed to
  reach the destination within the limit; this implementation has that
  limitation.

## 4. Kahn's Algorithm (`kahn_algorithm.cpp`)

**Problem:** Produce a topological ordering of a directed acyclic graph.

**Algorithm:**

1. Calculate the indegree of every vertex.
2. Push every vertex with indegree `0` into a queue.
3. Remove a vertex from the queue and add it to the result.
4. Decrement the indegree of each outgoing neighbor.
5. Enqueue a neighbor when its indegree becomes `0`.
6. Repeat until the queue is empty.

For a valid DAG, every vertex appears in the result. Kahn's algorithm can also
detect a cycle by checking whether the output has fewer than `V` vertices.

- Graph representation: linked adjacency lists
- Time: `O(V + E)`
- Auxiliary space: `O(V)`
- Output: one valid topological order

## 5. DFS Cycle Detection - Course Schedule (`course_schedule.cpp`)

**Problem:** Decide whether all courses can be completed, given prerequisite
pairs.

**Algorithm:**

1. Mark each course with two states:
   - `visited`: fully processed or currently being explored;
   - `recpath`: present in the current DFS recursion path.
2. Start DFS from every unvisited course.
3. For each prerequisite edge that points from the current course to another,
   recursively visit the neighbor.
4. If a neighbor is already in `recpath`, a back edge and therefore a cycle
   exists.
5. If no cycle is found, all courses can be completed.

- Graph representation: edge-list search
- Time: in this implementation, `O(V * E)` because each course repeatedly
  scans the entire prerequisite list
- Auxiliary space: `O(V)` for the visited array, recursion-path array, and
  recursion stack

## 6. DFS Topological Sort - Course Schedule II (`course_schedule2.cpp`)

**Problem:** Return a valid course ordering or an empty result for a cycle.

**Algorithm:**

1. Run recursive DFS cycle detection over the prerequisite graph.
2. If a cycle exists, return an empty vector.
3. Run DFS again with a stack.
4. After all prerequisites of a course have been visited, push the course onto
   the stack.
5. Pop the stack to obtain the course order.

The postorder position of DFS creates a topological order: a course is added
only after the courses it depends on.

- Graph representation: edge-list search
- Time: `O(V * E)` in this implementation
- Auxiliary space: `O(V)` for visited and recursion-path arrays, recursion
  stack, and output stack

## 7. Flood Fill (`flood_fill.cpp`)

**Problem:** Change the color of the four-directionally connected component
starting at a given cell.

**Algorithm:**

1. Save the original color.
2. If the target cell is outside the grid, already has the new color, or is
   not the original color, stop.
3. Change the current cell to the new color.
4. Recursively visit up, right, down, and left.

The original color is checked before and during recursion so that only the
connected region is changed.

- Grid traversal: recursive DFS
- Time: `O(m * n)`
- Auxiliary space: `O(m * n)` in the worst-case recursion stack

## 8. Number of Islands (`number_of_islands.cpp`)

**Problem:** Count separate connected regions of `1` cells in a binary grid.

**Algorithm:**

1. Initialize a visited matrix.
2. Scan every grid cell.
3. When an unvisited land cell is found:
   - increment the island count;
   - run DFS through all four-directionally adjacent land cells.
4. Mark visited cells so that the same island is not counted again.

- Grid traversal: recursive DFS
- Time: `O(m * n)`
- Auxiliary space: `O(m * n)` for the visited matrix and recursion stack

## 9. Number of Provinces (`number_of_provinces.cpp`)

**Problem:** Count connected components in an undirected city graph represented
by an adjacency matrix.

### DFS approach

1. Maintain a visited array for cities.
2. For every unvisited city, run DFS through direct connections.
3. Increment the province count after each DFS component.

- Time: `O(n^2)`
- Auxiliary space: `O(n)`

### Disjoint Set Union approach

1. Initialize each city as an independent set.
2. For every pair in the upper triangle of the adjacency matrix, unite cities
   joined by an edge.
3. Apply path compression while finding a set representative.
4. Count the number of cities that are their own representative.

- Time: `O(n^2)` for matrix scanning, with nearly constant amortized union/find
  operations
- Auxiliary space: `O(n)`
- Optimization: union by rank avoids excessively deep trees

## 10. Rotting Oranges (`rotting_oranges.cpp`)

**Problem:** Find the minimum number of minutes until every fresh orange rots,
or determine that some fresh orange can never be reached.

**Algorithm:**

1. Add every initially rotten orange to a queue with time `0`.
2. Mark those oranges as visited.
3. Process each queue state in FIFO order.
4. From a rotten orange, enqueue adjacent fresh oranges with time `+1`.
5. Track the maximum elapsed time.
6. After BFS, scan the grid and return `-1` if an unvisited fresh orange
   remains.

Using all initially rotten oranges as BFS sources simultaneously computes the
shortest distance from each fresh orange to the nearest rotten orange.

- Grid traversal: multi-source breadth-first search
- Time: `O(m * n)`
- Auxiliary space: `O(m * n)` for visited cells and the queue

## 11. Prim's Minimum Spanning Tree (`min_cost_to_connect_all_points.cpp`)

**Problem:** Find the minimum total Manhattan distance needed to connect every
point.

**Algorithm:**

1. Start from point `0` with cost `0`.
2. Use a min-priority queue for `{edgeCost, point}` candidates.
3. Pop the least-cost unprocessed point.
4. Mark it as selected and add its cost to the MST total.
5. Push the Manhattan distance from the selected point to every unselected
   point.
6. Repeat until all points are selected.

The Manhattan distance between points `(x1, y1)` and `(x2, y2)` is:
`|x1 - x2| + |y1 - y2|`.

- Graph representation: implicit complete graph
- Time: `O(n^2 log n)` with the implementation's edge-candidate queue
- Auxiliary space: `O(n^2)` in the worst case because the queue can contain
  many candidate edges

## 12. Disjoint Set Union (`disjoint_set_unioin.cpp`)

**Problem:** Maintain a collection of disjoint sets and efficiently merge or
find the set containing an element.

**Algorithm:**

1. Initialize `parent[i] = i` and `rank[i] = 0` for every element.
2. `find(x)` recursively follows parent links until it reaches the
   representative.
3. Apply path compression by assigning every visited node directly to the
   representative.
4. `union(A, B)` finds both representatives.
5. If they differ, attach the root with smaller rank below the root with
   larger rank. If ranks are equal, attach one below the other and increase
   the new root's rank.

- Location: `02-data-structures/graph/disjoint_set_unioin.cpp`
- Time: `O(alpha(n))` amortized per `find` and `union`
- Auxiliary space: `O(n)`

## 13. Undirected Graph Cycle Detection (`cycle_detection_in_graph.cpp`)

**Problem:** Determine whether an undirected graph contains a cycle.

### DFS approach

1. Mark the current vertex as visited.
2. Visit each unvisited neighbor recursively.
3. Pass the parent vertex to the DFS call.
4. If an already visited neighbor is not the parent, the graph has a cycle.

### BFS approach

1. Store `{vertex, parent}` in a queue.
2. Mark the starting vertex as visited.
3. Visit each neighbor.
4. Enqueue unvisited neighbors with the current vertex as parent.
5. If a visited neighbor is not the stored parent, a cycle is found.

For both approaches, run the traversal once from every unvisited vertex so
that disconnected components are checked.

- Graph representation: adjacency list
- Time: `O(V + E)` per traversal
- Auxiliary space: `O(V)`

## 14. Directed Graph Cycle Detection (`cylce_detection_in_directed_graph.cpp`)

**Problem:** Determine whether a directed graph contains a cycle.

**Algorithm:**

1. Track fully visited vertices with a `visited` array.
2. Track vertices in the current recursion path with a `recursionPath` array.
3. Visit every unvisited outgoing neighbor.
4. If a neighbor is already in the recursion path, the edge is a back edge and
   the graph contains a cycle.
5. Remove the current vertex from the recursion path when DFS returns.

Unlike undirected cycle detection, a visited vertex is not enough by itself
to prove a cycle; it must belong to the active DFS recursion path.

- Graph representation: adjacency list
- Time: `O(V + E)`
- Auxiliary space: `O(V)`

## 15. Graph Construction and Traversal (`build_graph.cpp`)

**Problem:** Build an undirected graph and print its adjacency list or BFS/DFS
traversal order.

**BFS algorithm:**

1. Mark source vertex `0` as visited and enqueue it.
2. Dequeue a vertex and print it.
3. Mark all unvisited neighbors visited and enqueue them.

**DFS algorithm:**

1. Start from an unvisited vertex.
2. Mark it visited and print it.
3. Recursively visit every unvisited neighbor.
4. Repeat for any disconnected components.

- Graph representation: undirected adjacency list
- Time: `O(V + E)`
- Auxiliary space: `O(V + E)`

## 16. Prim's Minimum Spanning Tree (`prim_alogrithm.cpp`)

**Problem:** Compute the minimum cost needed to connect all vertices of a
weighted undirected graph.

**Algorithm:**

1. Start from vertex `0` with distance `0`.
2. Push `{0, 0}` into a min-priority queue.
3. Pop a vertex and skip it if it is already in the MST.
4. Mark it selected and add its edge weight to the MST cost.
5. Push every outgoing edge to an unselected neighbor into the queue.
6. Repeat until the queue is empty.

- Graph representation: weighted adjacency list
- Time: `O((V + E) log V)`
- Auxiliary space: `O(V + E)`

## 17. Kruskal's Minimum Spanning Tree (`kriuskal_algorithm.cpp`)

**Problem:** Compute the minimum spanning tree cost using a sorted edge list.

**Algorithm:**

1. Initialize every vertex as a separate disjoint set.
2. Sort all edges in increasing weight order.
3. Scan the sorted edges.
4. Find the set representatives of both endpoint vertices.
5. If they differ, add the edge to the MST and union the sets.
6. Stop after selecting `V - 1` edges.

- Graph representation: edge list plus Disjoint Set Union
- Time: `O(E log E)`
- Auxiliary space: `O(V + E)`

## 18. DFS Topological Sorting (`topological_sorting.cpp`)

**Problem:** Produce a valid topological ordering of a directed acyclic graph.

**Algorithm:**

1. Initialize every vertex as unvisited.
2. Run DFS from each unvisited vertex.
3. Before returning from DFS, push the current vertex onto a stack.
4. After all components are processed, pop vertices from the stack.

The DFS postorder ensures that a vertex appears after all vertices reachable
from it.

- Graph representation: directed adjacency list
- Time: `O(V + E)`
- Auxiliary space: `O(V)`

## 19. Critical Connections (`critical_connections.cpp`)

**Problem:** Find every connection whose removal disconnects an undirected
network.

**Algorithm:**

1. Run DFS from every unvisited vertex, assigning each visited vertex a
   discovery time and initial low-link value.
2. After exploring a tree-edge child, propagate its low-link value to the
   current vertex.
3. If `low[child] > discovery[current]`, the child subtree has no back edge
   reaching the current vertex or an ancestor, so that connection is a bridge.
4. For a visited non-parent neighbor, update the low-link value with its
   discovery time.

- Graph representation: undirected adjacency list
- Time: `O(V + E)`
- Auxiliary space: `O(V + E)`, including the adjacency list and DFS stack

## Algorithm Summary

| Problem | Main algorithm | Graph/model type | Main structure |
|---|---|---|---|
| Bellman-Ford | Edge relaxation | Weighted directed graph | Adjacency list |
| Dijkstra | Greedy shortest path | Weighted graph with non-negative edges | Min-heap |
| Cheapest flights | Queue shortest-path search | Weighted directed graph with stop constraint | Queue |
| Kahn | Indegree-based topological sort | DAG | Queue |
| Course Schedule | DFS cycle detection | Directed prerequisite graph | Recursion |
| Course Schedule II | DFS cycle detection + postorder | Directed prerequisite graph | Recursion and stack |
| Flood Fill | DFS region traversal | 2D grid | Recursion |
| Number of Islands | DFS component counting | 2D grid | Recursion and visited matrix |
| Number of Provinces | DFS or DSU | Adjacency matrix | Recursion or parent/rank arrays |
| Rotting Oranges | Multi-source BFS | 2D grid | Queue |
| Minimum Spanning Tree | Prim | Implicit complete weighted graph | Min-heap |
| Disjoint Set Union | Union/find with path compression | Dynamic sets | Parent and rank arrays |
| Undirected cycle detection | DFS or BFS with parent tracking | Undirected graph | Recursion or queue |
| Directed cycle detection | DFS with recursion-path tracking | Directed graph | Recursion |
| Graph construction/traversal | BFS or DFS | Undirected graph | Queue or recursion |
| Prim | Greedy minimum spanning tree | Weighted undirected graph | Min-heap |
| Kruskal | Sorted-edge greedy MST + DSU | Weighted undirected graph | Edge list and union-find |
| DFS topological sort | DFS postorder | Directed acyclic graph | Recursion and stack |
| Critical connections | Tarjan discovery/low-link DFS | Undirected graph | Adjacency list and recursion |
