# C++ Programming and DSA Practice

A collection of C++ examples and problem solutions organized as a learning path: fundamentals, data structures, algorithms, and problem-solving practice.

## Repository structure

```text
01-fundamentals/
  binary-and-bitwise/
  functions/
  math/
  oop/
  patterns/
  pointers/
  recursion/
02-data-structures/
  arrays-and-vectors/
  graph/
  linked-lists/
  stacks-and-queues/
  trees/
  standard-library/
    algorithms/
    containers/
  strings/
03-algorithms/
  recursion-and-backtracking/
  searching/
  sorting/
04-problem-solving/
  leetcode/
    arrays/
    design/
    graphs/
    math/
    recursion/
    strings/
    trees/
```

Use the numbered top-level directories to follow the learning path. Keep general
practice examples in the fundamentals, data-structures, or algorithms sections;
keep platform-specific challenge solutions under `04-problem-solving/leetcode/`
and organize them by topic.

All solution files follow `snake_case.cpp` naming and include header comments
documenting time and space complexity alongside self-contained test cases.

## LeetCode array solutions

The array-problem solutions are in `04-problem-solving/leetcode/arrays/`:

- `container_with_most_water.cpp` calculates the maximum area of water a
  container can hold between two vertical lines using two pointers.
- `find_duplicate_number.cpp` finds the repeated number without modifying the
  input array.
- `find_missing_and_repeated_values.cpp` finds the repeated and missing values
  in an `n x n` matrix.
- `find_missing_and_repeated_values_frequency.cpp` finds repeated and missing
  matrix values using frequency counting.
- `four_sum.cpp` finds all unique quadruplets that sum to the target.
- `gas_station.cpp` finds the unique gas-station start index that allows
  completing a circular route.
- `majority_element.cpp` identifies a majority element using the Boyer-Moore
  voting algorithm.
- `maximum_subarray_sum.cpp` finds the maximum sum of any contiguous subarray
  using Kadane's algorithm.
- `product_of_array_except_self.cpp` returns the product of all elements except
  the current index without using division.
- `sliding_window_maximum.cpp` returns the maximum value for every fixed-size
  sliding window in an array.
- `stock_buy_and_sell.cpp` calculates the maximum profit from buying and selling
  a stock once.
- `subarray_sum_equals_k.cpp` counts non-empty subarrays whose sum equals `k`.
- `three_sum.cpp` finds all unique triplets in the array that sum to zero.
- `trapping_rain_water.cpp` calculates trapped rainwater using two-pointer and
  prefix-maximum approaches.
- `two_sum.cpp` finds the indices of two numbers that add up to the target.

## LeetCode design solutions

The design-problem solutions are in `04-problem-solving/leetcode/design/`:

- `lru_cache.cpp` implements an LRU cache with average constant-time lookup,
  insertion, and eviction.
- `my_queue_using_stacks.cpp` implements a FIFO queue using two stacks.
- `my_stack_using_queues.cpp` implements a LIFO stack using two queues.

## LeetCode tree solutions

The tree-problem solutions are in `04-problem-solving/leetcode/trees/`:

- `same_tree.cpp` checks whether two binary trees have identical structure and
  node values.
- `subtree_of_another_tree.cpp` checks whether one binary tree is a subtree of
  another.
- `diameter_of_binary_tree.cpp` calculates the diameter (longest path between
  any two nodes) of a binary tree.
- `lowest_common_ancestor_of_a_binary_tree.cpp` finds the lowest common ancestor
  (LCA) of two given nodes in a binary tree.
- `lowest_common_ancestor_of_a_bst.cpp` finds the lowest common ancestor of two
  nodes in a binary search tree using its ordering property.
- `construct_binary_tree_from_preorder_and_inorder_traversal.cpp` reconstructs
  a binary tree from its preorder and inorder traversals.
- `binary_tree_paths.cpp` returns all root-to-leaf paths in a binary tree
  formatted as strings.
- `maximum_width_of_binary_tree.cpp` finds the maximum level width, including
  gaps between non-null nodes.
- `binary_tree_inorder_traversal.cpp` returns node values in inorder using
  iterative Morris traversal with O(1) auxiliary space.
- `flatten_binary_tree_to_linked_list.cpp` flattens a binary tree in place into
  a preorder linked list using reverse-preorder recursion.
- `convert_sorted_array_to_binary_search_tree.cpp` builds a height-balanced
  binary search tree from a sorted array.
- `validate_binary_search_tree.cpp` verifies that every node satisfies the
  strict ordering bounds of a binary search tree.
- `minimum_difference_between_bst_nodes.cpp` finds the minimum difference
  between any two node values in a binary search tree.
- `binary_search_tree_iterator.cpp` iterates through a BST in inorder using
  O(h) stack space and amortized O(1) time per `next()` call.
- `kth_smallest_element_in_a_bst.cpp` finds the kth smallest value using
  recursive inorder traversal.
- `construct_binary_search_tree_from_preorder_traversal.cpp` constructs a
  binary search tree from its preorder traversal using recursive bounds.
- `recover_binary_search_tree.cpp` restores two swapped BST node values using
  recursive inorder traversal.
- `populating_next_right_pointers_in_each_node.cpp` connects each node to its
  next right node in a perfect binary tree using constant auxiliary space.

## LeetCode graph solutions

The graph-problem solutions are in `04-problem-solving/leetcode/graphs/`:

- `cheapest_flights_within_k_stops.cpp` finds the cheapest route with a
  queue-based search that tracks route costs and stop counts.
- `number_of_islands.cpp` counts the four-directionally connected groups of
  land using recursive depth-first search.
- `rotting_oranges.cpp` finds the minimum time for fresh oranges to rot using
  multi-source breadth-first search.
- `course_schedule.cpp` determines whether all courses can be completed by
  detecting cycles in the prerequisite graph with recursive DFS.
- `course_schedule2.cpp` returns a valid ordering of courses using cycle
  detection and DFS-based topological sorting.
- `flood_fill.cpp` recolors a four-directionally connected image region using
  recursive depth-first search.
- `number_of_provinces.cpp` counts connected groups of cities using recursive
  depth-first search or disjoint set union on the adjacency matrix.
- `min_cost_to_connect_all_points.cpp` finds the minimum Manhattan-distance
  spanning tree using Prim's algorithm.
- `bellman_ford.cpp` computes single-source shortest paths in a weighted
  directed graph (supporting negative weights) using the Bellman-Ford algorithm.
- `dijkstra_algorithm.cpp` computes single-source shortest paths in a weighted
  graph with non-negative weights using Dijkstra's algorithm and a min-heap.
- `kahn_algorithm.cpp` computes a topological ordering of a directed acyclic
  graph using Kahn's BFS-based indegree algorithm.

## LeetCode math solutions

The math-problem solutions are in `04-problem-solving/leetcode/math/`:

- `count_primes.cpp` counts prime numbers less than `n` using the Sieve of
  Eratosthenes.
- `power.cpp` computes a number raised to a power using binary exponentiation.

## LeetCode recursion solutions

The recursion-problem solutions are in `04-problem-solving/leetcode/recursion/`:

- `check_valid_knight_tour.cpp` checks whether a grid describes a valid knight's
  tour of a chessboard.
- `combination_sum.cpp` finds combinations of candidate numbers that sum to a
  target.
- `fibonacci_number.cpp` computes the `n`th Fibonacci number recursively.
- `n_queens.cpp` solves the N-Queens problem by placing queens without attacking
  one another.
- `palindrome_partitioning.cpp` returns all partitions of a string in which
  every substring is a palindrome.
- `permutations.cpp` generates all permutations of the input array.
- `subset.cpp` generates all subsets of an integer array.
- `subset2.cpp` generates all distinct subsets of an integer array that may
  contain duplicates.
- `sudoku_solver.cpp` solves a Sudoku board using recursive backtracking.

## LeetCode string solutions

The string-problem solutions are in `04-problem-solving/leetcode/strings/`:

- `first_unique_character_in_a_string.cpp` returns the index of the first
  non-repeating character in a string.

## Running a Program

Compile any source file with a C++17-compatible compiler:

```bash
g++ -std=c++17 path/to/program.cpp -o program
./program
```

On Windows with MinGW:

```powershell
g++ -std=c++17 path\to\program.cpp -o program.exe
.\program.exe
```

Compiled executables are excluded from version control through
[`.gitignore`](./.gitignore).
