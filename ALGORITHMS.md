# C++ Algorithms and Data Structures Guide

This guide and the [complete source index](./ALGORITHM_INDEX.md) are maintained manually.

This page explains the main techniques. For the per-file list, see the [C++ source index](./ALGORITHM_INDEX.md); the index links to detailed walk-throughs for each project area.

## Algorithm explanations

### Searching

**Linear search** checks elements one by one, taking `O(n)` time.
**Binary search** repeatedly discards half of a sorted search range, taking
`O(log n)` time. Modified binary search handles structures such as rotated
arrays and mountain arrays. Binary search on the answer instead searches a
numeric answer range and uses a feasibility check to decide which half can
still contain the optimum; the check must be monotonic. The allocation,
painter-partition, and aggressive-cows examples use this last pattern.

Examples: [`linear_search.cpp`](./02-data-structures/arrays-and-vectors/linear_search.cpp),
[`binary_search.cpp`](./03-algorithms/searching/binary_search.cpp),
[`search_in_rotated_sorted_array.cpp`](./03-algorithms/searching/search_in_rotated_sorted_array.cpp),
[`aggressive_cow.cpp`](./03-algorithms/searching/aggressive_cow.cpp),
[`book_allocation.cpp`](./03-algorithms/searching/book_allocation.cpp).

### Sorting and divide-and-conquer

Bubble sort swaps adjacent out-of-order values; selection sort repeatedly
selects the smallest remaining value; insertion sort inserts each next value
into the sorted prefix. These simple sorts take `O(n^2)` time in the general
case. Merge sort divides the input, sorts each half, then merges in `O(n log n)`
time and `O(n)` auxiliary space. Quicksort partitions around a pivot and is
`O(n log n)` on average but `O(n^2)` in the worst case. The inversion counter
also counts cross-half inversions during merge. Sorting 0s, 1s, and 2s uses
three-way partitioning; next permutation finds the next lexicographic
arrangement by pivot, successor, and suffix reversal.

Examples: [`bubble_sort.cpp`](./03-algorithms/sorting/bubble_sort.cpp),
[`insertion_sort.cpp`](./03-algorithms/sorting/insertion_sort.cpp),
[`selection_sort.cpp`](./03-algorithms/sorting/selection_sort.cpp),
[`merge_sort.cpp`](./03-algorithms/sorting/merge_sort.cpp),
[`quick_sort.cpp`](./03-algorithms/sorting/quick_sort.cpp),
[`count_inversion.cpp`](./03-algorithms/sorting/count_inversion.cpp),
[`sort_arrays_0_1_2.cpp`](./03-algorithms/sorting/sort_arrays_0_1_2.cpp).

### Array techniques: two pointers, windows, prefixes, and greedy scans

Two pointers move through a sequence while maintaining an invariant,
often reducing a nested search to one pass. In sorted two-/three-/four-sum
problems, sorting enables pointer moves that eliminate impossible candidates.
A sliding window maintains information about a contiguous range as its
boundaries move. For maximum-in-window, a monotonic deque stores candidate
indices in decreasing value order, so each index enters and leaves once.

A prefix sum stores cumulative totals; `prefix[j] - prefix[i]` gives the sum of
the range `(i, j]`. Pairing prefix sums with a frequency map counts target-sum
subarrays in linear expected time. Kadane's algorithm maintains the best
subarray ending at the current position:
`endingHere = max(value, endingHere + value)`. Boyer-Moore voting cancels
different values to find a possible majority candidate, which must be
verified if a majority is not guaranteed. Greedy one-pass choices solve
single-transaction stock profit and gas-station feasibility.

Examples: [`container_with_most_water.cpp`](./04-problem-solving/leetcode/arrays/container_with_most_water.cpp),
[`three_sum.cpp`](./04-problem-solving/leetcode/arrays/three_sum.cpp),
[`sliding_window_maximum.cpp`](./04-problem-solving/leetcode/arrays/sliding_window_maximum.cpp),
[`subarray_sum_equals_k.cpp`](./04-problem-solving/leetcode/arrays/subarray_sum_equals_k.cpp),
[`maximum_subarray_sum.cpp`](./04-problem-solving/leetcode/arrays/maximum_subarray_sum.cpp),
[`majority_element.cpp`](./04-problem-solving/leetcode/arrays/majority_element.cpp),
[`gas_station.cpp`](./04-problem-solving/leetcode/arrays/gas_station.cpp).

### Recursion, backtracking, and dynamic programming

Recursion solves a problem by calling the same logic on smaller inputs;
every recursive path needs a base case. Backtracking explores choices,
abandons a partial solution when it cannot work, and undoes a choice before
trying another. Its search space can be exponential, as with subsets,
permutations, N-Queens, Sudoku, and maze paths.

Dynamic programming is useful when subproblems overlap: compute each state
once and reuse it, either by memoizing recursion or filling a table. Not every
recursive solution is dynamic programming: the Fibonacci example is recursive
and recomputes subproblems. Kadane's maximum-subarray recurrence is a compact
one-state dynamic program. The combination-sum and palindrome-partitioning
examples enumerate answers with backtracking rather than memoized DP.

Examples: [`n_queens.cpp`](./04-problem-solving/leetcode/recursion/n_queens.cpp),
[`sudoku_solver.cpp`](./04-problem-solving/leetcode/recursion/sudoku_solver.cpp),
[`subset.cpp`](./04-problem-solving/leetcode/recursion/subset.cpp),
[`permutations.cpp`](./04-problem-solving/leetcode/recursion/permutations.cpp),
[`fibonacci_number.cpp`](./04-problem-solving/leetcode/recursion/fibonacci_number.cpp),
[`rat_maze.cpp`](./03-algorithms/recursion-and-backtracking/rat_maze.cpp).

### Graph algorithms

Graphs are stored as adjacency lists (efficient for sparse graphs) or
matrices. DFS explores a path deeply before returning; BFS explores by
distance layers and finds shortest paths in unweighted graphs. Cycle detection
tracks the parent in undirected graphs and the active recursion path in
directed graphs. Topological ordering is valid only for a DAG: DFS uses
reverse postorder, while Kahn's algorithm repeatedly removes zero-indegree
vertices.

Dijkstra's min-heap algorithm finds shortest paths with non-negative weights.
Bellman-Ford repeatedly relaxes every edge and supports negative weights
(but a negative cycle prevents finite shortest distances). A stop-limited
flight search must retain the number of edges/stops as part of the state;
one cheapest-cost value per city can discard a more expensive route that uses
fewer stops. Prim grows a minimum spanning tree (MST) from a starting vertex;
Kruskal sorts edges and accepts an edge only when Disjoint Set Union (DSU)
shows it joins two components. DSU uses path compression and union by rank to
make set operations nearly constant amortized time. Tarjan's low-link DFS also
finds bridges and articulation points: a bridge disconnects a component when
removed, while an articulation point increases the number of components. A
non-root DFS vertex is an articulation point when a child subtree cannot reach
an ancestor above it (`low[child] >= discovery[current]`); a DFS root is one
only when it has multiple DFS children. Kosaraju's algorithm finds strongly
connected components with two DFS passes: record finish order, transpose the
edges, then traverse in decreasing finish-time order.

Examples: [`dijkstra_algorithm.cpp`](./04-problem-solving/leetcode/graphs/dijkstra_algorithm.cpp),
[`bellman_ford.cpp`](./04-problem-solving/leetcode/graphs/bellman_ford.cpp),
[`kahn_algorithm.cpp`](./04-problem-solving/leetcode/graphs/kahn_algorithm.cpp),
[`topological_sorting.cpp`](./02-data-structures/graph/topological_sorting.cpp),
[`kriuskal_algorithm.cpp`](./02-data-structures/graph/kriuskal_algorithm.cpp),
[`prim_alogrithm.cpp`](./02-data-structures/graph/prim_alogrithm.cpp),
[`disjoint_set_unioin.cpp`](./02-data-structures/graph/disjoint_set_unioin.cpp),
[`articulation_point.cpp`](./02-data-structures/graph/articulation_point.cpp),
[`strongly_connected_graph.cpp`](./02-data-structures/graph/strongly_connected_graph.cpp),
[`critical_connections.cpp`](./04-problem-solving/leetcode/graphs/critical_connections.cpp).

### Grid traversal

A grid can be treated as a graph whose vertices are cells and whose
edges connect neighboring cells. DFS visits an entire connected region, so
it can recolor a component or count islands. Multi-source BFS starts from all
initial sources at once; its layers give the minimum number of steps from the
nearest source, as in Rotting Oranges. Mark cells when they are enqueued or
entered to prevent repeated work.

Examples: [`flood_fill.cpp`](./04-problem-solving/leetcode/graphs/flood_fill.cpp),
[`number_of_islands.cpp`](./04-problem-solving/leetcode/graphs/number_of_islands.cpp),
[`rotting_oranges.cpp`](./04-problem-solving/leetcode/graphs/rotting_oranges.cpp).

### Tree algorithms

Tree DFS traversals differ by when the current node is processed:
preorder is node-left-right, inorder is left-node-right, and postorder is
left-right-node. In a BST, values in the left subtree are smaller and values
in the right subtree are larger; inorder traversal therefore visits values
in sorted order. BFS with a queue processes one level at a time and supports
level widths and top/bottom views. Other examples use recursion to calculate
height, diameter, path results, and lowest common ancestors, or reconstruct
trees from traversal orders. Morris inorder traversal temporarily threads
predecessor pointers to achieve `O(1)` auxiliary space, then restores them.

Examples: [`binary_tree_inorder_traversal.cpp`](./04-problem-solving/leetcode/trees/binary_tree_inorder_traversal.cpp),
[`binary_search_tree.cpp`](./02-data-structures/trees/binary_search_tree.cpp),
[`maximum_width_of_binary_tree.cpp`](./04-problem-solving/leetcode/trees/maximum_width_of_binary_tree.cpp),
[`diameter_of_binary_tree.cpp`](./04-problem-solving/leetcode/trees/diameter_of_binary_tree.cpp),
[`construct_binary_tree_from_preorder_and_inorder_traversal.cpp`](./04-problem-solving/leetcode/trees/construct_binary_tree_from_preorder_and_inorder_traversal.cpp).

### Linked lists, stacks, queues, and caches

Linked-list algorithms change node links rather than shifting array
elements. Fast and slow pointers find a middle node and detect cycles; cycle
entry can be found by resetting one pointer after the meeting. Reversal and
group reversal update links while keeping track of the previous, current, and
next nodes.

A stack is LIFO and a queue is FIFO. A monotonic stack keeps values or indices
in sorted order so each item is pushed and popped at most once; this supports
next-greater/previous-smaller, stock-span, and histogram-area problems in
`O(n)` time. An LRU cache combines a hash map for average `O(1)` lookup with a
doubly linked list for average `O(1)` recency updates and eviction.

Examples: [`linked_list_cycle_ii.cpp`](./02-data-structures/linked-lists/linked_list_cycle_ii.cpp),
[`reverse_nodes_in_k_group.cpp`](./02-data-structures/linked-lists/reverse_nodes_in_k_group.cpp),
[`next_greater_element.cpp`](./02-data-structures/stacks-and-queues/next_greater_element.cpp),
[`largest_rectangle_in_histogram.cpp`](./02-data-structures/stacks-and-queues/largest_rectangle_in_histogram.cpp),
[`lru_cache.cpp`](./04-problem-solving/leetcode/design/lru_cache.cpp),
[`my_queue_using_stacks.cpp`](./04-problem-solving/leetcode/design/my_queue_using_stacks.cpp).

### String algorithms

Two-pointer scans compare characters from both ends for palindrome
checks. A fixed-size sliding window plus character counts checks whether a
permutation occurs in a string. Other examples scan runs of equal characters
for compression, reverse word order, or remove matching substrings. The key
choice is the maintained state: indices, a frequency table, or a stack of
partially processed characters.

Examples: [`valid_palindrome.cpp`](./02-data-structures/strings/valid_palindrome.cpp),
[`permutation_in_string.cpp`](./02-data-structures/strings/permutation_in_string.cpp),
[`string_compression.cpp`](./02-data-structures/strings/string_compression.cpp),
[`reverse_words.cpp`](./02-data-structures/strings/reverse_words.cpp).

### Math and bit manipulation

Euclid's algorithm computes `gcd(a, b)` by repeatedly replacing the
pair with `(b, a % b)` until the remainder is zero. The Sieve of Eratosthenes
marks multiples of each prime to find all primes below a limit in
`O(n log log n)` time. Exponentiation by squaring halves the exponent at each
step, giving `O(log n)` power computation. Binary/decimal conversion uses
place values or repeated division. A positive integer is a power of two
exactly when `n & (n - 1)` is zero.

Examples: [`gcd.cpp`](./01-fundamentals/math/gcd.cpp),
[`count_primes.cpp`](./04-problem-solving/leetcode/math/count_primes.cpp),
[`power.cpp`](./04-problem-solving/leetcode/math/power.cpp),
[`power_of_two.cpp`](./01-fundamentals/binary-and-bitwise/power_of_two.cpp),
[`binary_to_decimal.cpp`](./01-fundamentals/binary-and-bitwise/binary_to_decimal.cpp).

### Foundations and library examples

Some files teach building blocks rather than a standalone algorithm:
arrays and vectors, pointers and references, classes and object-oriented
design, console pattern generation, and C++ standard-library containers and
algorithms. These concepts support the problem-solving implementations above;
for example, vectors store adjacency lists and arrays, while queues, stacks,
maps, sets, and priority queues implement the core operations of BFS,
frequency counting, and greedy graph algorithms.

Examples: [`vector.cpp`](./02-data-structures/standard-library/containers/vector.cpp),
[`map.cpp`](./02-data-structures/standard-library/containers/map.cpp),
[`sort.cpp`](./02-data-structures/standard-library/algorithms/sort.cpp),
[`basics.cpp`](./01-fundamentals/oop/basics.cpp),
[`basic.cpp`](./01-fundamentals/pointers/basic.cpp).

## Deep file-by-file explanations

- [Fundamentals](./algorithm-details/01-fundamentals.md)
- [Arrays and graphs](./algorithm-details/02-arrays-and-graphs.md)
- [Linked lists, stacks, queues, and strings](./algorithm-details/03-lists-stacks-strings.md)
- [Trees and standard library](./algorithm-details/04-trees-and-standard-library.md)
- [Algorithms and problem-solving](./algorithm-details/05-algorithms-and-problems.md)

These guides explain each source's approach, steps, correctness insight, complexity, and assumptions. When adding a source file, add its detailed walk-through to the matching guide as well as running the generator.

## Related references

- [Complete C++ source index](./ALGORITHM_INDEX.md)
- [Detailed graph algorithms guide](./04-problem-solving/leetcode/graphs/ALGORITHMS.md)
