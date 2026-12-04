# Trees and C++ Standard Library: Explanation Guide

This guide covers every `.cpp` file in the trees and standard-library folders. Each source link is relative to this document (`algorithm-details/`), so `..` points back to the project root. Complexity is for the operation or demonstration described; for trees, `n` is the number of nodes and `h` is tree height, while standard-container bounds are per operation unless stated otherwise.

## Trees

### [binary_search_tree.cpp](../02-data-structures/trees/binary_search_tree.cpp)

This file implements an unbalanced binary search tree (BST). Its ordering rule is that values less than a node go left, while values greater than or equal to it go right. Consequently, an inorder traversal visits values in nondecreasing order; equal keys are permitted and are inserted into the right subtree.

- **Construction and insertion:** `buildbst` begins with a null root and inserts the input values one at a time. `insert` recursively follows the ordering rule until it finds a null child, allocates a node there, and returns each subtree root on the way back up. Returning the root preserves the links when an initially empty tree is created or a child changes.
- **Search:** `search` compares the key with the current node. Equality succeeds; otherwise only the one subtree that could contain the key is searched. A missing child ends the search unsuccessfully.
- **Inorder traversal:** `inorder` visits left subtree, node, then right subtree. This is useful for checking the BST ordering and prints sorted values for this tree.
- **Deletion:** `delnode` first searches for the key using the same ordering. A matching leaf is replaced by null. A matching node with one child is replaced by that child. For two children, it copies the minimum value from the right subtree (the inorder successor) into the node, then recursively deletes that successor from the right subtree. This preserves the ordering: the successor is no smaller than the node's left values and is the smallest value that can occupy the node's position.

Search, insertion, and deletion take `O(h)` time and `O(h)` recursive stack space. An approximately balanced tree gives `O(log n)` height; sorted or otherwise unlucky insertion orders can produce a chain with `O(n)` height and stack depth. Inorder traversal takes `O(n)` time and `O(h)` stack space; storing the nodes takes `O(n)`. `buildbst` accepts its vector by value, so it also copies the input in `O(n)` time and storage. Duplicates follow the implementation's right-on-equality insertion rule, but deletion removes one matching occurrence, not every duplicate. The sample ignores `delnode`'s return value, which is safe for its deletion of a non-root node; callers deleting the root must assign the returned root. The program does not free all remaining nodes.

### [binary_tree.cpp](../02-data-structures/trees/binary_tree.cpp)

The builder reconstructs a general binary tree from a preorder serialization in which `-1` denotes a null child. `buildtree` consumes the next value using the shared `idx`: a sentinel produces an empty child; otherwise it creates a node, recursively builds its left child, then its right child. The sample resets `idx` before building. This is a serialization format, not a BST format: node values need not be ordered.

The three depth-first traversals differ only in when they visit the current node: preorder is node/left/right, inorder is left/node/right, and postorder is left/right/node. `levelorder` uses a FIFO `queue` to visit nodes by increasing depth. A null pointer is placed in the queue as a level separator; when it is removed, a newline is printed and another separator is queued if nodes remain. Children are enqueued left before right, so values on each level are printed left to right.

Building and each traversal take `O(n)` time. Recursive build and depth-first traversals use `O(h)` call-stack space. Level-order traversal uses `O(w)` queue space where `w` is the maximum level width (at most `O(n)`). The serialized vector must be a complete, well-formed preorder encoding with a sentinel for every absent child: unlike some other builders in this folder, this version does not check `idx` against the vector size, so malformed or truncated input can read out of bounds. The level-order routine handles a null root by printing a blank line.

### [height_count_tree.cpp](../02-data-structures/trees/height_count_tree.cpp)

This file computes three independent tree summaries using recursive decomposition. For each non-null node, `height` computes the heights of both children and returns one plus the larger height; the null-tree height is defined as zero, so a leaf has height one. `count` adds the node itself to the counts of its two subtrees, with an empty subtree contributing zero. `sum` similarly adds the node's value to the two subtree sums, with an empty subtree contributing zero. Each function returns a result for its whole subtree, which makes the same logic apply at every recursive level.

Each summary visits all `n` nodes once, taking `O(n)` time and `O(h)` recursion space. The three calls in `main` each perform their own traversal, so the combined work remains `O(n)` (three linear passes). The builder uses preorder plus `-1` null sentinels and a resettable global index; it assumes a well-formed serialization and does not check for exhaustion. `sum` and the node values use `int`, so sufficiently large totals can overflow. An empty tree has height, count, and sum all equal to zero.

### [identical_tree.cpp](../02-data-structures/trees/identical_tree.cpp)

`isIdentical` compares two trees position by position. If either pointer is null, the subtrees match only when both pointers are null; this tests shape as well as value. Otherwise, the current values must match and both corresponding child pairs must recursively match. The `&&` conditions short-circuit, so a known mismatch stops further comparison. This is a structural/value comparison, not a test of whether two trees contain the same values in some different arrangement.

The traversal takes `O(n)` time in the worst case when trees match, and stops earlier at a mismatch. Its auxiliary space is `O(h)` for the active recursion path. Two empty trees are identical; an empty and nonempty tree are not. The preorder builders include a bounds check and use `-1` as the null marker, so input must still obey that encoding (a node value of `-1` cannot be represented). The examples compare two matching trees and then a tree with a different shape.

### [inorder_predecessor_successor.cpp](../02-data-structures/trees/inorder_predecessor_successor.cpp)

This file finds the inorder predecessor and successor of a key in a BST. During the iterative search, when the key is smaller than the current value, that node is a possible successor and the search moves left; when the key is larger, that node is a possible predecessor and the search moves right. These candidates are the closest values encountered on the path that bound the absent key, too. If the key is found, the predecessor is refined to the rightmost (largest) node of its left subtree, and the successor to the leftmost (smallest) node of its right subtree. Those are exactly the adjacent values in inorder order.

The search and any extreme-node walks together take `O(h)` time and `O(1)` auxiliary space. The code assumes a valid BST with distinct keys, that the requested key exists, and that it has both a predecessor and a successor: it unconditionally dereferences `pred` and `succ` when returning. Thus the sample's key `7` is safe, but a missing key, a minimum/maximum key, a one-node tree, or an empty tree can cause a null-pointer dereference. The helpers are only safe to call with non-null subtree roots.

### [kth_level.cpp](../02-data-structures/trees/kth_level.cpp)

`kthlevel` prints values on the requested level using a one-based convention: the root is level 1. A null pointer contributes nothing. At level 1, the current node is printed; the function then calls both children with `k - 1`, so their level 1 corresponds to the parent's next level. Left is traversed before right, giving left-to-right order within the target level. The sample asks for level 3.

The recursion visits nodes above and on the requested level; its worst-case time is `O(n)` and stack use is `O(h)`. If `k` exceeds the tree height, it prints nothing. The intended input is `k >= 1`; for zero or a negative value, the function does not stop at the requested level and instead traverses the tree without printing (decrementing `k` until null pointers are reached). The builder uses the preorder/null-sentinel representation and checks the vector bound.

### [largest_bst_in_bt.cpp](../02-data-structures/trees/largest_bst_in_bt.cpp)

The input is an arbitrary binary tree, and the goal is to return the node count of its largest BST subtree. `helper` performs a postorder traversal so that each node can decide whether its entire subtree is a BST after receiving summaries for both children. An `info` summary carries the subtree minimum, maximum, and size when it is a BST; for an empty child, the summary is `(INT_MAX, INT_MIN, 0)`. Empty-child sentinels make the strict ordering check work at leaves.

At a node, the whole subtree is a BST only if `node->data > left.max` and `node->data < right.min`. If so, its size is `left.sz + right.sz + 1`, and its min/max are extended from the node and child summaries. Otherwise, the returned size is the larger already-computed BST size from either child. Returning `INT_MIN` as the failed subtree's minimum and `INT_MAX` as its maximum prevents a parent from mistakenly treating that invalid subtree as ordered. This bottom-up summary is the key invariant: a child summary contains everything its parent needs, so no subtree is rescanned.

Every node is processed once: `O(n)` time and `O(h)` recursive stack space. The comparison is strict, so duplicate values do not qualify as a BST under this implementation. The sentinel scheme assumes real node values do not collide with `INT_MIN` or `INT_MAX`; boundary-valued data can invalidate the summary logic. The sample tree's largest valid BST subtree has three nodes (the subtree rooted at `5`).

### [merge_two_sorted_bst.cpp](../02-data-structures/trees/merge_two_sorted_bst.cpp)

Each input is assumed to be a BST. An inorder traversal of each produces a sorted vector. `merge2BST` then performs the standard two-pointer merge: compare the current values, append the smaller, advance that vector's index, and finally append whichever vector has remaining elements. The merged vector is sorted. `buildBSTfromsorted` chooses the middle element as the root, recursively builds the left half and right half, and stops when the index interval is empty. Choosing midpoints keeps the resulting tree height-balanced, unlike inserting a sorted sequence one value at a time.

The two inorder traversals, vector merge, and balanced reconstruction each take `O(n1 + n2)` total time. The vectors require `O(n1 + n2)` additional storage, and the builder uses `O(log(n1 + n2))` recursion depth for its balanced result (in addition to traversal recursion of `O(h1 + h2)`). Empty input trees are supported. The input ordering must actually satisfy the BST property for inorder output to be sorted. Equal values are preserved; the reconstruction permits equal values on either side of the midpoint, so applications that require a strict duplicate-placement convention should define and enforce that convention separately.

### [top_view.cpp](../02-data-structures/trees/top_view.cpp)

The file demonstrates top and bottom views using breadth-first traversal and horizontal distance (HD). The root has HD 0; a left edge subtracts one and a right edge adds one. A `map` from HD to value both records the selected node for each vertical column and emits columns from smallest to largest HD.

For the **top view**, BFS visits shallower nodes before deeper ones. The first node encountered at a given HD is recorded and never replaced, yielding the uppermost visible value. For the **bottom view**, every encountered node overwrites the value for its HD, so after BFS the last recorded value for each column is printed. When several nodes have equal depth and HD, the queue's left-child-before-right-child ordering determines which tied candidate is selected (top keeps the first; bottom keeps the last). This tie policy is an implementation choice; some definitions leave such ties unspecified.

Each view visits `n` nodes and performs map operations, giving `O(n log n)` time and `O(n)` worst-case queue/map storage. A null root returns without output. The builder assumes a valid preorder/null-sentinel sequence and checks for exhaustion.

### [transform_to_sum_tree.cpp](../02-data-structures/trees/transform_to_sum_tree.cpp)

`sumtree` mutates the tree in postorder. It first obtains the return values from the left and right subtrees, then adds those two totals to the current node's existing value. It returns the updated node value, which is now the sum of the **original values** in that node's subtree. Postorder matters: the children must be transformed and report their subtree totals before the parent is updated. The invariant is that each recursive return is the original-value total for that complete subtree.

This exact transformation leaves each node holding its original value plus all original descendant values. It is not the alternate convention sometimes called a sum tree, where a node is replaced only by the sum of its descendants and leaves become zero. The sample's preorder values become `15 2 12 4 5`. Runtime is `O(n)` and recursion space is `O(h)`. The operation is destructive; calling it again uses already-transformed values and changes the result further. Totals use `int`, so large sums may overflow. A null subtree returns zero.

## Standard-library operation guides

These programs demonstrate standard-library facilities rather than implementing custom container or sorting algorithms. Complexity below describes the standard operation used; exact internal representations are library-implementation details unless the standard specifies a bound.

### [algorithms/other.cpp](../02-data-structures/standard-library/algorithms/other.cpp)

This file exercises several `<algorithm>` and utility operations:

- `reverse(vec.begin(), vec.end())` reverses the complete vector in place. The following call reverses the half-open subrange `[begin()+1, begin()+5)`: the element at the first iterator is included and the element at the second is excluded. Both calls take linear work in the number of elements reversed and use constant auxiliary space.
- `next_permutation` advances a range to its next lexicographic permutation; `prev_permutation` moves to the previous one. If there is no such permutation, either function rearranges to the opposite extreme and returns `false`. The code ignores that return value. Since `"abcdef"` is already the first ascending permutation, its previous-permutation call wraps it to descending order; the next permutation of the other string is the immediately following arrangement.
- `max(4, 5)` and `min(3, 5)` compare two values. `max_element` and `min_element` scan the current vector and return iterators to an extremum; dereferencing is valid here because the vector is nonempty. These scans are `O(n)`.
- `binary_search` checks membership in `vec1` and returns a Boolean. Its range must be sorted according to the same ordering used by the search; the sample vector is ascending. With vector iterators, the search takes `O(log n)` comparisons.
- `swap(a, b)` exchanges two values in place.

The vector's full and subrange reversals mutate it before the extrema operations, so those extrema refer to the reordered vector, not the initial ordering. Empty ranges are valid for reverse/permutation operations, but dereferencing an extrema iterator from an empty range is not. `binary_search` on an unsorted range has no useful correctness guarantee.

### [algorithms/sort.cpp](../02-data-structures/standard-library/algorithms/sort.cpp)

The first `std::sort` orders an integer array in ascending order using the default comparison. The second uses `greater<int>()` to order it descending. The vector of pairs is first sorted with the default pair ordering, which compares `.first` and then `.second` lexicographically. It is then sorted with `comparator`, which orders by `.second` ascending and breaks ties by `.first` ascending. The comparator returns `false` for equal pairs, satisfying the required strict ordering for this data.

Each sort takes `O(n log n)` comparisons under the standard's complexity guarantee; this is not a quadratic custom sorting algorithm. The comparator itself takes `O(1)` time. `std::sort` is not stable, so equivalent elements need not retain their input order; use a stable sort only when that property is required. The comparator passed to sorting must define a strict weak ordering. The ranges must be valid; an empty range is allowed.

### [containers/deque.cpp](../02-data-structures/standard-library/containers/deque.cpp)

The program initializes a `deque<int>` with `{1, 2, 3}` and uses a range-based loop to print each value on its own line in sequence order. A deque is a sequence container that supports efficient operations at both ends and random-access indexing; unlike a vector, its elements need not occupy one contiguous memory block. This particular demonstration does not add, remove, or access elements by index—the source comment's broader description is not reflected in the code.

Creating the three-element deque and iterating over it take `O(n)` total work and `O(n)` storage, with constant-time iterator advancement per element. Empty deques simply produce no loop output. Front/back element access requires a nonempty deque; that precondition is not needed for this range iteration.

### [containers/list.cpp](../02-data-structures/standard-library/containers/list.cpp)

`std::list<int>` is a doubly linked sequence. `push_back(1)` appends, `push_front(2)` prepends, and `emplace_back(3)` constructs and appends an element at the end. `pop_back()` then removes `3`, and `pop_front()` removes `2`; iteration therefore prints the remaining value, `1`. Insertions and removals at either end are constant time, as is insertion/removal at a known iterator; reaching an arbitrary position requires traversal because a list has no random-access indexing.

The five end operations take `O(1)` each; the final traversal is `O(n)` and the container uses `O(n)` storage. `pop_front` and `pop_back` require a nonempty list. The sequence in this program satisfies that precondition for both calls.

### [containers/map.cpp](../02-data-structures/standard-library/containers/map.cpp)

`std::map<string, int>` stores unique keys in comparator order. The subscript assignments insert keys that are absent (value-initializing the mapped value first) or update existing keys. `insert` and `emplace` add the camera and mouse entries; `erase("tv")` removes the television entry. A range loop visits the remaining key/value pairs in ascending key order. `find("camera")` returns an iterator that can be compared with `end()` to test whether a key exists, and `count("laptop")` returns zero or one for a unique-key map.

The `multimap` section permits multiple equivalent keys. It inserts four `"tv"` entries and then calls `erase(m1.find("tv"))`; erasing by iterator removes just that one element, unlike `erase("tv")`, which would remove every matching key. Both map types are ordered associative containers: lookup, insertion, and erasure by key are `O(log n)`; iterating over all entries is `O(n)`. Iterators returned by `find` must be checked before dereferencing, as the code does for `camera`. The spelling `"hadphones"` is simply the literal key used by this example.

### [containers/pair.cpp](../02-data-structures/standard-library/containers/pair.cpp)

`std::pair` groups two values together without imposing a container or algorithm. The first examples show direct access through `.first` and `.second`, including a pair whose first member is a `char` and a nested pair whose second member is itself a pair. A vector then stores several `pair<int,int>` values: `push_back({7,8})` appends a value, while `emplace_back(9,10)` constructs the pair at the end. The range loop prints each component.

Pair construction and member access are constant time. Appending to the vector is amortized `O(1)` per element, and displaying all `n` pairs is `O(n)`; the vector stores `O(n)` pairs. Pair members are accessed directly; a pair has no independent empty/missing state.

### [containers/queue.cpp](../02-data-structures/standard-library/containers/queue.cpp)

The first adapter is a FIFO `queue`: each `push` appends at the back, `front` reads the oldest item, and `pop` removes it. The loop checks `empty()` before reading and drains values in insertion order (`10, 20, 30`). A `priority_queue` instead exposes the highest-priority value at `top()`. Its default ordering makes a max-heap, so these inserted integers are removed in descending order. The third adapter supplies `greater<int>` as its comparator, making the smallest element the top and producing ascending extraction order.

For `queue`, insertion, front access, and removal are constant time. For a `priority_queue`, `top()` is `O(1)` and `push`/`pop` are `O(log n)`; draining `n` elements is `O(n log n)`. Each container holds `O(n)` values. `front()`/`top()` and `pop()` require a nonempty container; all loops guard those operations with `empty()`.

### [containers/set.cpp](../02-data-structures/standard-library/containers/set.cpp)

`std::set<int>` stores unique values in sorted order. Inserting `10`, `20`, `30`, and `40` and iterating prints them in ascending order. `lower_bound(20)` returns an iterator to the first value not less than 20 (20 here); `upper_bound(20)` returns the first value strictly greater than 20 (30 here). These are ordered-bound queries, not indexes.

Insertion and each bound lookup take `O(log n)` time; full iteration is `O(n)` and storage is `O(n)`. Inserting a duplicate would not create another element. A bound query can return `end()` when no qualifying value exists, so it must be checked before dereferencing. The sample's inserted values ensure both returned iterators are valid.

### [containers/stack.cpp](../02-data-structures/standard-library/containers/stack.cpp)

`std::stack` is a LIFO adapter: values are pushed and read/removed at the top. Initially `s1` receives `1, 2, 3`; `s2.swap(s1)` exchanges the contents, leaving `s1` empty and `s2` with three values, which explains the printed sizes `0` and `3`. A separate stack `s` receives the same values, so `top()` prints `3`; repeatedly printing and popping then produces `3, 2, 1`.

Push, top access, pop, and swapping stacks are constant-time operations under the usual underlying-container behavior. Draining `n` elements takes `O(n)` time and the stacks use `O(n)` storage. `top()` and `pop()` require a nonempty stack; the draining loop checks `empty()` before both.

### [containers/vector.cpp](../02-data-structures/standard-library/containers/vector.cpp)

The vector begins as `{1, 2, 3, 4, 5}`. `push_back(6)` appends and `pop_back()` removes that appended value. The checked `at(2)`, `front()`, and `back()` accesses therefore print `3`, `1`, and `5`. Erasing `begin()` removes the first element and shifts the remaining values left; erasing `[begin(), begin()+2)` then removes the first two elements of the shortened vector, leaving `{4, 5}`.

There is an important invalid operation next: `vec.begin() + 3` is past `vec.end()` when the vector contains only two elements. `vector::insert` requires a valid insertion position in the closed iterator range `[begin(), end()]`; using this out-of-range iterator has undefined behavior. Therefore the program has no reliable behavior from that insertion onward, including the subsequent `clear`, `empty`, `size`, `capacity`, or iterator-loop output. If the insertion position were valid, `clear()` would remove all elements and make `empty()` true and `size()` zero; capacity is not required to shrink and is implementation-dependent.

For valid uses, `at` is constant time and performs bounds checking; `front`/`back` are constant time but require a nonempty vector. `push_back` is amortized `O(1)`, `pop_back` is `O(1)`, and erasing or inserting near the beginning/middle is `O(n)` because later elements shift. `clear()` is linear in the number of elements removed. Forward and reverse iterators traverse in their respective directions; the loops shown after the invalid insertion would be empty after a successful `clear`.
