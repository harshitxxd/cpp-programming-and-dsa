# Arrays and Graphs: Source-by-Source Explanation

This guide describes what each listed program actually does, including behavior and limitations visible in its implementation. Complexity uses `n` for array/vector length, `r × c` for matrix dimensions, `V` for vertices, and `E` for edges. Unless stated otherwise, graph traversals assume valid vertex indices and the usual simple-graph input.

## Arrays and vectors

### [2d_vectors.cpp](../02-data-structures/arrays-and-vectors/2d_vectors.cpp)

This is a small demonstration of a `vector<vector<int>>`: the outer vector holds three row vectors, each with three integers. The nested loops visit rows in order and, for each row, visit exactly the elements in that row, printing one row per output line. The key invariant is that `i` stays within the outer vector and `j` stays within the current row; using `v[i].size()` also works if rows have different lengths. It does not perform a matrix algorithm or modify the data. Traversal takes O(r × c) time for a rectangular matrix (more precisely, time proportional to the total number of elements) and O(1) auxiliary space, excluding the already-created vector.

### [diagonal_sum.cpp](../02-data-structures/arrays-and-vectors/diagonal_sum.cpp)

The function loops over the row index of a square matrix and reads the main-diagonal cell `matrix[i][i]` plus the opposite-diagonal cell `matrix[i][n-i-1]`, avoiding adding the same center cell twice for odd `n`. However, the code assigns `sum = matrix[i][i]` on every iteration instead of accumulating with `sum += ...`; consequently it discards all earlier rows and returns only the diagonal contribution for the final row. For the supplied 4 × 4 matrix, that result is `matrix[3][3] + matrix[3][0]`, or 29. The intended two-diagonal total would require accumulation, but this guide documents the existing behavior. The loop is O(n) time and O(1) extra space; it assumes `n` is positive and no larger than the fixed second dimension of 4.

### [find_min_max.cpp](../02-data-structures/arrays-and-vectors/find_min_max.cpp)

The program scans the six hard-coded integers once, keeping the smallest value seen so far in `smallest` and the largest seen so far in `largest`. Initializing to `INT_MAX` and `INT_MIN` ensures the first array value replaces both sentinels, even when values are negative. After processing each prefix, those variables represent the minimum and maximum of that prefix, which is why the final values are the extrema of the complete array. It takes O(n) time and O(1) auxiliary space. The current example fixes `size` at 6; a generalized version must handle an empty input separately because the sentinels would otherwise be returned as if they were real values.

### [intersection_of_arrays.cpp](../02-data-structures/arrays-and-vectors/intersection_of_arrays.cpp)

`intersection` compares each of the five elements in `arr1` with all five elements in `arr2`, printing a value whenever a pair matches. The nested loops make no assumptions about sorting and use constant auxiliary storage. This is a pairwise-match operation rather than a set intersection: repeated values can be printed multiple times (once for every matching pair), and the function hard-codes both lengths as 5. For general lengths `n` and `m`, it takes O(nm) time and O(1) extra space. The arrays must actually contain at least five elements in this implementation.

### [linear_search.cpp](../02-data-structures/arrays-and-vectors/linear_search.cpp)

The function checks elements from index 0 upward and immediately returns the index of the first element equal to `target`; if the loop finishes, it returns `-1`. The loop invariant is that every index before `i` has already been checked and none matched. No ordering is required, and duplicate matches resolve to the earliest index. The worst-case time is O(n), the best case is O(1), and auxiliary space is O(1). The caller must pass a size that does not exceed the actual array length.

### [matrix.cpp](../02-data-structures/arrays-and-vectors/matrix.cpp)

This interactive demonstration reads nine integers into a fixed 3 × 3 array, prints the matrix row by row, changes the center entry at `[1][1]` to 10, and prints `[1][2]` followed by the updated center. Its `linearsearch` helper then scans row-major and returns the first matching `(row, column)` pair, or `(-1, -1)` if the requested key 9 is absent. The search invariant is that every cell preceding the current `(i, j)` has already been tested. Input, display, and search each take O(r × c) time; the fixed matrix and pair use O(1) extra space. The dimensions are fixed by the function parameter `matrix[][3]` and the main program, so it is not a general runtime-sized matrix routine.

### [maximum_row_col_sum.cpp](../02-data-structures/arrays-and-vectors/maximum_row_col_sum.cpp)

The program reads and displays a fixed 3 × 3 matrix, then computes the largest row total and largest column total independently. Each row or column accumulator is reset to zero, filled by summing its three entries, and compared against a running maximum initialized to `INT_MIN`, so negative-only rows or columns are still handled. `maximum_row_sum` traverses `matrix[i][j]`; `maximum_col_sum` traverses `matrix[j][i]`. Both are O(r × c) time and O(1) auxiliary space. The column routine’s indexing and the declared `[3][3]` parameter rely on square dimensions; callers must pass dimensions consistent with the fixed storage. The program also relies on standard declarations for `INT_MIN` and `max`, so explicit `<climits>` and `<algorithm>` includes would improve portability.

### [pass_by_reference.cpp](../02-data-structures/arrays-and-vectors/pass_by_reference.cpp)

`changearr` doubles each of the three array elements and prints each updated value, after which `main` prints the same updated array. Although the filename describes passing by reference, the parameter `int arr[]` is adjusted by C++ to a pointer parameter; it points at the caller’s original array storage, so writes are visible in `main` rather than affecting a copy. The loop’s state is that entries before `i` have been doubled while later entries are unchanged. Runtime is O(n), with O(1) auxiliary space. The passed size must be within the actual array bounds.

### [reverse_array.cpp](../02-data-structures/arrays-and-vectors/reverse_array.cpp)

The function maintains two indices at the ends of the array and swaps their elements, moving the left index right and the right index left until they meet or cross. After each swap, the outer portions of the array are already in their final reversed positions; the unprocessed middle remains between the indices. It mutates the original array in place and then the program prints it. It takes O(n) time and O(1) auxiliary space; an empty array is naturally skipped by the `start <= end` condition, and the size must describe valid array storage.

### [reverse_vector.cpp](../02-data-structures/arrays-and-vectors/reverse_vector.cpp)

This performs the same inward two-pointer reversal as the array example, but accepts a `vector<int>&`, so the caller’s vector is changed directly. Its invariant is that the elements outside the current `[start, end]` range have already been placed in reversed order. It takes O(n) time and O(1) extra space. The implementation converts `nums.size() - 1` to `int`; it is intended for ordinary nonempty vectors whose size fits in `int`. For an empty vector, the subtraction occurs as an unsigned operation before conversion, so handling emptiness explicitly would be safer and more portable.

### [search_2d_matrix.cpp](../02-data-structures/arrays-and-vectors/search_2d_matrix.cpp)

This searches a matrix whose rows are sorted and whose row ranges are globally ordered (the last value of a row is smaller than the first value of the next). It first binary-searches the row ranges: if `target` lies between the first and last values of a middle row, `searchinrow` binary-searches that row; otherwise it discards rows that cannot contain the target. The key invariant is that any possible match remains inside the current candidate row interval, then inside the selected row’s candidate column interval. The time is O(log r + log c), equivalently O(log(rc)) for positive dimensions, and auxiliary space is O(1). It assumes a nonempty rectangular matrix with sorted rows and globally nonoverlapping ordered ranges; `matrix[0]` is accessed without an empty-input check.

### [search_2d_matrix2.cpp](../02-data-structures/arrays-and-vectors/search_2d_matrix2.cpp)

For a matrix with each row and each column sorted in ascending order, the search starts at the top-right cell. If that value is too large, it eliminates the current column because every value below is at least as large; if too small, it eliminates the current row because every value to the left is no larger. Thus each iteration removes one whole row or column while preserving all possible matches. It takes O(r + c) time and O(1) extra space, not logarithmic time as the source comment suggests. It requires a nonempty rectangular matrix sorted independently by rows and columns; the implementation reads the first row before checking dimensions.

### [spiral_matrix.cpp](../02-data-structures/arrays-and-vectors/spiral_matrix.cpp)

`spiralOrder` tracks the unvisited rectangle using inclusive top, bottom, left, and right boundaries. Each pass appends the top edge, right edge, bottom edge in reverse, and left edge upward, then moves all four boundaries inward. The single-row and single-column guards prevent adding an edge twice after the rectangle collapses. Every cell is appended once, so the traversal is O(r × c) time and the returned result uses O(r × c) space (the boundary state itself is O(1)). The routine assumes a nonempty rectangular matrix because it reads `mat[0].size()` immediately; `print` also copies its matrix argument before traversal.

### [sum_of_array.cpp](../02-data-structures/arrays-and-vectors/sum_of_array.cpp)

`sumofarr` starts its accumulator at zero and adds each of the six array elements exactly once, returning the total for `main` to print. After processing index `i`, `sum` is the total of the prefix ending at `i`, which establishes that the final accumulator is the full sum. It takes O(n) time and O(1) auxiliary space. The caller-supplied size must match a valid portion of the array; an empty array would correctly produce zero.

### [two_pointer_pairsum.cpp](../02-data-structures/arrays-and-vectors/two_pointer_pairsum.cpp)

The function places one pointer at each end of the vector and compares their sum with the target. If the sum is too large it moves the right pointer left; if too small it moves the left pointer right. These moves only eliminate impossible pairs when the vector is sorted in nondecreasing order. On a match it returns the two indices (not the values); if there is no match it returns an empty vector. The scan is O(n) time and O(1) auxiliary space besides the result, but the vector is passed by value, so making the argument copy costs O(n) time and space. The demo prints `ans[0]` and `ans[1]` without checking for failure, so its chosen target must have a pair; a general caller must check for an empty result.

### [unique_elements.cpp](../02-data-structures/arrays-and-vectors/unique_elements.cpp)

For every element, the nested loop counts how many positions in the whole array contain an equal value, then prints the element only if that count is exactly one. It therefore prints values with frequency one, rather than reducing the array to one copy of each distinct value. The outer loop preserves original order, and each eligible value appears once because it has only one position. Runtime is O(n²), with O(1) auxiliary space. It works without sorting and handles an empty array by printing nothing.

## Graph data structures and algorithms

### [articulation_point.cpp](../02-data-structures/graph/articulation_point.cpp)

This is Tarjan’s DFS method for finding articulation vertices (cut vertices) in an undirected adjacency-list graph. On entry, `dt[u]` receives the next discovery timestamp and `low[u]` starts at that timestamp. `low[u]` summarizes the earliest-discovered vertex reachable from `u`'s DFS subtree by following tree edges and at most one back edge. After exploring an unvisited child `v`, the algorithm propagates `low[v]` into `low[u]`; for a visited non-parent neighbor, it uses that neighbor's discovery time. A non-root `u` is a cut vertex if some DFS child cannot reach an ancestor above `u` (`low[v] >= dt[u]`), because removing `u` separates that child's subtree. A DFS root is a cut vertex only when it has more than one DFS-tree child; the root rule is special because it has no parent to connect the child subtrees. The outer loop starts DFS in each disconnected component. The traversal work is O(V + E), but inserting up to A articulation vertices into `std::set` costs O(A log A), making the full method O(V + E + A log A), or O(V + E + V log V) in the worst case. Auxiliary space is O(V) for timestamps, recursion, and the set (the adjacency list itself is O(V + E)). It prints unique cut vertices in sorted order and returns their count. The method assumes a simple undirected graph; parent tracking by vertex does not correctly distinguish parallel edges. Its timestamp arrays are resized but not reinitialized if this method is called again on the same object, so it is designed for one call per object. For the sample graph, the cut vertices are 1 and 4.

### [build_graph.cpp](../02-data-structures/graph/build_graph.cpp)

The `graph` class stores an undirected graph as an array of adjacency lists. `addedge` appends each endpoint to the other endpoint’s list, and `printadlist` displays those lists. `bfs` begins only at vertex 0, marks a vertex when enqueuing it, and prints vertices in nondecreasing distance from that source; its visited mark prevents duplicate queue entries. In contrast, `dfs` loops over every vertex and recursively starts a traversal whenever it finds an unvisited one, so it prints all connected components. Building the adjacency list costs O(V + E); each traversal costs O(V + E) across its visited component(s), with O(V) visited/queue/recursion storage. BFS assumes at least one vertex because it unconditionally accesses 0. The adjacency-list array is allocated with `new` and has no destructor in this demo.

### [cycle_detection_in_graph.cpp](../02-data-structures/graph/cycle_detection_in_graph.cpp)

This checks an undirected graph for a cycle using two independent traversals. DFS records the parent vertex: an unvisited neighbor is recursively explored, while a visited neighbor other than the parent indicates a back-edge and therefore a cycle. BFS uses queue entries `(vertex, parent)` and applies the same test. Both outer routines start a search from each unvisited vertex, covering disconnected graphs; the invariant is that the only already-seen edge ignored is the one returning to the vertex’s parent. Each variant is O(V + E) time with O(V) visited, queue/recursion storage (the DFS implementation also copies each visited vertex’s neighbor list). The parent-vertex test assumes a simple undirected graph; parallel edges to a parent are not distinguished as separate edges and can hide a multigraph cycle.

### [cylce_detection_in_directed_graph.cpp](../02-data-structures/graph/cylce_detection_in_directed_graph.cpp)

The program detects a directed cycle with DFS and two boolean states: `vis` means a vertex has ever been visited, while `repath` means it is still on the current recursive path. An edge to a vertex already on that path is a directed back-edge and proves a cycle; an edge to a visited vertex that is no longer on the path does not by itself prove a cycle. On successful completion of a vertex’s descendants, it clears `repath[curr]`. The outer loop covers disconnected directed components. Time is O(V + E); visited arrays and recursion use O(V) space. The directed edge is stored only from `u` to `v`, and vertex indices must be valid.

### [disjoint_set_unioin.cpp](../02-data-structures/graph/disjoint_set_unioin.cpp)

This demonstrates Disjoint Set Union (Union-Find), representing each component as a parent-pointer tree. `find(x)` follows parent links to the representative and compresses the traversed path on return. `unionbyrank` first finds both representatives, does nothing if they already match, and otherwise attaches the shallower-ranked root below the deeper one; equal ranks are joined and the surviving root’s rank increases. The invariant is that all members of one set lead to one root, and distinct sets have distinct roots. With path compression and union by rank, operations are amortized O(α(n)) each, where α is the inverse Ackermann function; parent/rank storage is O(n). `getinfo` prints the current parent and rank arrays, which are implementation state rather than a canonical set listing. Indices must be in `[0, n)`.

### [kriuskal_algorithm.cpp](../02-data-structures/graph/kriuskal_algorithm.cpp)

Kruskal’s algorithm sorts the stored undirected weighted edges from lightest to heaviest, then scans them in that order. The disjoint-set structure determines whether an edge joins two different components; only such edges are accepted, because accepting an edge within one component would create a cycle. `count` tracks accepted edges and the loop stops after `V - 1`, the number required for a spanning tree. The safe-edge principle is that the lightest edge crossing between current components can be included in some minimum spanning tree. Sorting dominates at O(E log E), with near-constant amortized DSU work per edge; storage is O(V + E). The routine prints the accumulated cost but does not check whether it accepted `V - 1` edges: on a disconnected input it prints a minimum-spanning-forest cost, not a valid MST indication. It assumes undirected edges and valid vertices.

### [prim_alogrithm.cpp](../02-data-structures/graph/prim_alogrithm.cpp)

This implements Prim’s minimum-spanning-tree algorithm using a min-priority queue of `(edge weight, vertex)` candidates. Starting with `(0, 0)`, it repeatedly takes the cheapest candidate whose vertex is not yet in the tree, marks that vertex, adds the candidate weight, and inserts its outgoing edges to vertices not yet included. The invariant is that the accepted vertices form one connected tree, and the heap contains candidate edges crossing from that tree to its unvisited neighbors; selecting the cheapest such edge is safe for an MST. With a binary heap this is O((V + E) log E), commonly expressed as O(E log V) for a connected simple graph, and O(V + E) auxiliary storage in the worst case. The code starts only from vertex 0 and never checks whether all vertices were reached, so disconnected inputs yield only the component-0 tree cost; it also assumes `V > 0`. Adjacency entries are `(neighbor, weight)`.

### [strongly_connected_graph.cpp](../02-data-structures/graph/strongly_connected_graph.cpp)

This program finds strongly connected components (SCCs) in a directed graph
with Kosaraju's two-pass depth-first-search algorithm. Two vertices belong to
the same SCC exactly when each can reach the other. The first DFS (`toposort`)
visits every vertex, then pushes it onto a stack only after finishing all its
outgoing descendants. This produces decreasing finish-time order when the
stack is popped. The program then builds the transpose graph by reversing
every edge, resets the visited array, and repeatedly starts a DFS from the
next unvisited vertex popped from the stack. Each such DFS on the transpose
prints one complete SCC.

The ordering is essential: collapsing each SCC into one vertex forms a DAG.
The first-pass finish times order these components so the next unassigned
component can be explored on the transpose without spilling into a component
that should have been processed separately. Reversing all edges preserves
reachability within an SCC, while reversing edges between components reverses
the condensation DAG's direction.

Both passes and the transpose construction take O(V + E) time, for O(V + E)
total. The adjacency list and transpose together use O(V + E) storage; the
visited array, finish-time stack, and recursive DFS call stack use O(V)
additional space. The outer loops cover disconnected graphs. This
implementation prints the vertices in each component rather than returning a
collection, and the order of components and vertices within them depends on
adjacency-list insertion order. It assumes every edge endpoint is in
`[0, V)`; recursive DFS can also exhaust the call stack on a sufficiently deep
graph.

### [topological_sorting.cpp](../02-data-structures/graph/topological_sorting.cpp)

The DFS topological sort marks a vertex, recursively visits each unvisited outgoing neighbor, and pushes the vertex onto a stack only after all descendants finish. Reversing this finishing order by popping the stack places each prerequisite before the vertices reachable from it. The outer loop includes disconnected components. Each vertex and directed edge is processed once, so time is O(V + E); visited state, recursion, and the output stack use O(V) space. This implementation does not detect cycles, so the result is guaranteed to be a topological ordering only when the input is a DAG; for cyclic input it still prints an ordering-like sequence without reporting failure.

## LeetCode graph solutions

### [bellman_ford.cpp](../04-problem-solving/leetcode/graphs/bellman_ford.cpp)

The graph is represented as outgoing weighted edges, and `bellman` initializes all distances to `INT_MAX` except the source at zero. It makes `V` passes over every vertex’s outgoing edges, relaxing an edge whenever the current distance to its destination can be improved. Each pass can extend the set of paths whose best distances have been discovered; after `V - 1` passes, shortest simple paths are represented when there is no reachable negative cycle. The implementation runs one extra pass but does not use it to detect negative cycles. Its loops take O(VE) time and the distance array is O(V); because the graph parameter is passed by value, this call also copies O(V + E) graph storage. Important correctness hazards: it adds an edge weight to `dist[u]` without first checking that `u` is reachable, so `INT_MAX + weight` can overflow for unreachable vertices; it also does not report reachable negative cycles. Distances and weights must fit in `int`, and safe use requires handling unreachable vertices and excluding reachable negative cycles.

### [cheapest_flights_within_k_stops.cpp](../04-problem-solving/leetcode/graphs/cheapest_flights_within_k_stops.cpp)

The solution builds a directed weighted adjacency list and queues route states `(city, cost, stops)`, starting with the source at cost 0 and stops `-1`. That initial counter makes the first flight produce zero intermediate stops; the code enqueues a next city only when `stops + 1 <= k`, thereby allowing at most `k + 1` flight edges. A global `dist[city]` records the cheapest cost seen so far, and a queue state is expanded along outgoing flights if the resulting cost improves that value. It returns `-1` if the destination remains unreachable. The graph conversion costs O(V + E); route states are re-enqueued on improvements, so the work and queue space depend on the number `P` of queued improvements (at most O(P·E) by a coarse bound, with O(V + P) stored state), rather than having the standard bounded O(kE) guarantee of a level-by-level relaxation. The implementation assumes nonnegative prices and valid endpoints; for a robust stop-constrained shortest-path guarantee, retain best costs by both city and number of edges/stops or relax a fixed number of rounds. It handles `src == dst` as cost 0.

### [course_schedule.cpp](../04-problem-solving/leetcode/graphs/course_schedule.cpp)

Each prerequisite pair is interpreted as `[course, prerequisite]`; the DFS follows edges from a prerequisite to the course that depends on it. `vis` marks courses explored at any time and `recpath` marks the active recursion chain. Encountering a neighbor already on that active chain is a cycle, so `canFinish` returns false; otherwise all courses can be completed. This is a cycle-detection form of the standard DAG criterion. The implementation scans the entire prerequisite list for every visited course, giving O(VE + V) time rather than O(V + E), plus O(V) visitation and recursion space. It does not build an adjacency list; the input pairs are retained by reference. It assumes each prerequisite pair has two valid course indices.

### [course_schedule2.cpp](../04-problem-solving/leetcode/graphs/course_schedule2.cpp)

This first performs DFS cycle detection on prerequisite edges `[course, prerequisite]`, following each edge from prerequisite to dependent course. If there is a back-edge to the active recursion path, it returns an empty ordering. If the graph is acyclic, it clears the visitation state, performs a second DFS, and pushes each course after all dependent courses reached from it; popping that stack gives a valid prerequisite-first order. Every isolated course is included by the outer loops. Both passes scan all prerequisite pairs for every visited course, so time is O(VE + V), and recursion/visited/stack/result storage is O(V) beyond the input. An empty result means a cycle (except that zero courses also naturally produces an empty result); prerequisite pairs must contain valid indices.

### [critical_connections.cpp](../04-problem-solving/leetcode/graphs/critical_connections.cpp)

This finds bridges in an undirected network using discovery times `dt` and low-link values `low`. DFS assigns a timestamp on entry; after exploring child `v`, it propagates `low[v]` upward. The edge `(u, v)` is a bridge precisely when `low[v] > dt[u]`: the child subtree cannot reach `u` or any ancestor through a back edge, so removing that tree edge disconnects the graph. For a visited neighbor other than the parent, the algorithm lowers `low[u]` with that neighbor’s discovery time. The outer loop handles disconnected components. It takes O(V + E) time and O(V + E) space including adjacency and DFS arrays. The parent-vertex check assumes the usual simple graph (parallel edges need edge IDs to distinguish a back edge from the tree edge); vertices and endpoint pairs must be valid.

### [dijkstra_algorithm.cpp](../04-problem-solving/leetcode/graphs/dijkstra_algorithm.cpp)

This builds an outgoing weighted adjacency list and uses a min-heap of `(tentative distance, vertex)` pairs, seeded with source distance zero. Whenever a popped vertex is scanned, every outgoing edge is relaxed against the current `dist[u]`; a successful improvement updates the destination distance and pushes a fresh heap entry. The invariant behind Dijkstra is that with nonnegative edge weights, the smallest unsettled tentative distance is finalized before any longer route could improve it. This implementation does not discard stale heap entries or explicitly mark finalized vertices, which can cause redundant scans, but it still uses the latest distance array when relaxing. With duplicate heap entries it is O((V + E) log E) in the usual bound (often written O((V + E) log V) for ordinary sparse graphs); graph storage plus distances/heap is O(V + E). Weights must be nonnegative and distance arithmetic must not overflow. The graph is passed by value, adding an O(V + E) copy.

### [flood_fill.cpp](../04-problem-solving/leetcode/graphs/flood_fill.cpp)

The recursive DFS recolors the four-directionally connected region containing `(sr, sc)`. It first rejects out-of-bounds cells, cells already equal to the new color, and cells whose original color differs from the seed color. It recolors a valid cell before recursing to its four neighbors; changing it immediately acts as the visited mark and prevents revisiting it. The result is the same image object, modified in place. If the region contains `q` pixels, work is O(q), bounded by O(r × c), and recursion is O(q) stack space in the worst case. The explicit `image[i][j] == newcolor` stop makes the same-color case terminate without needless recursion. It assumes a nonempty rectangular image and valid seed coordinates.

### [kahn_algorithm.cpp](../04-problem-solving/leetcode/graphs/kahn_algorithm.cpp)

Kahn’s algorithm computes each vertex’s indegree, queues all zero-indegree vertices, and repeatedly removes one, appends it to the result, and decrements the indegree of its outgoing neighbors. A neighbor joins the queue exactly when all its incoming prerequisites have been removed. This yields a topological ordering for a DAG because each selected vertex has no remaining predecessor. Building indegrees and processing adjacency lists takes O(V + E) time, with O(V) indegree, queue, and result storage. This program only prints the vertices it processes; it does not compare the result length with `V`, so on a cyclic graph it silently prints a partial sequence rather than reporting the cycle. `addedge` represents directed edges.

### [min_cost_to_connect_all_points.cpp](../04-problem-solving/leetcode/graphs/min_cost_to_connect_all_points.cpp)

The complete graph on the input points has Manhattan edge weight `|x₁-x₂| + |y₁-y₂|`. Prim’s algorithm is applied without explicitly storing that complete graph: after accepting a point, the code computes its distance to each point not yet in the tree and pushes those candidate edges into a min-heap. Popping the cheapest candidate for a previously unvisited point adds its weight to the MST total; stale candidates for already visited points are skipped. The invariant is the same as Prim’s: every accepted edge is the cheapest current connection from the tree to an outside point. Up to O(n²) candidates are pushed, giving O(n² log n) time and O(n²) heap space; the visited array adds O(n). It assumes at least one point, with each point containing two coordinates. Coordinate differences and their sum must fit in `int`.

### [number_of_islands.cpp](../04-problem-solving/leetcode/graphs/number_of_islands.cpp)

The outer grid scan starts a DFS whenever it finds an unvisited land cell (`'1'`). That DFS marks all land reachable by up, right, down, and left moves; after it returns, the component has been fully counted, so the island total increases once. The visited matrix is separate from the input grid, so the grid is not modified. Every cell is examined at most a constant number of times, giving O(r × c) time and O(r × c) space for visited state and worst-case recursion. Diagonal contact does not connect islands. The implementation assumes a nonempty rectangular grid containing `'0'` and `'1'`; it accesses `grid[0]` without an empty-grid check.

### [number_of_provinces.cpp](../04-problem-solving/leetcode/graphs/number_of_provinces.cpp)

The class provides two ways to count connected groups in a city adjacency matrix. `findCircleNum` starts DFS from each unvisited city and follows every matrix entry equal to 1; each new DFS root contributes one province. `findCircleNumUsingDSU` initializes one set per city, unions connected pairs from the upper triangle, then counts representative roots. DFS takes O(n²) time because it scans matrix rows; DSU also scans O(n²) entries, with near-constant amortized union/find overhead. Each method uses O(n) auxiliary space (plus O(n) DFS stack in the worst case). Province connectivity is undirected, so the input matrix is expected to be symmetric; the DSU method only reads its upper triangle. Both versions assume a square matrix.

### [rotting_oranges.cpp](../04-problem-solving/leetcode/graphs/rotting_oranges.cpp)

The algorithm is multi-source BFS: it initially queues every rotten orange with time 0 and marks those cells visited. Each fresh four-directional neighbor is marked as soon as it is enqueued with time one greater than its parent, ensuring it is processed only once and reached at its earliest possible minute. `minutes` tracks the largest popped time. A final scan returns `-1` if any fresh orange was never reached; otherwise it returns the elapsed minutes, including 0 when there was no fresh orange to begin with. Each cell is enqueued at most once, so time and auxiliary space are O(r × c). The code uses a separate visited matrix and does not change orange values in `grid`; it assumes a nonempty rectangular grid with values 0, 1, and 2.
