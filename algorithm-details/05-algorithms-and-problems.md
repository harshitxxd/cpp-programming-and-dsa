# Algorithms and Problem-Solving Guide

This guide explains every `.cpp` source in `03-algorithms/` and in
`04-problem-solving/leetcode/`, except `leetcode/graphs/`. Each heading links to
the implementation. Complexity is for the implementation as written; space
usually means auxiliary space and excludes returned results unless noted.

## Algorithm implementations

### Recursion and backtracking

#### [rat_maze.cpp](../03-algorithms/recursion-and-backtracking/rat_maze.cpp)

The depth-first search starts at `(0,0)`, rejects out-of-bounds, blocked (`0`),
and currently visited (`-1`) cells, and records the direction string when it
reaches the bottom-right cell. It tries down, up, left, and right in that order.
Before exploring neighbors it marks the current cell visited; after all branches
return, it restores the cell to `1`, so other paths can use it.

**State and correctness.** `path` describes exactly the moves from the start to
the current cell, while `-1` marks cells on only the active route. Thus a route
cannot loop, and restoring the mark makes the search enumerate other simple
routes without carrying stale state. **Complexity:** at most `O(4^(n²))` search
work (a loose exponential upper bound); recursion depth is `O(n²)`. Because
`path` is passed by value, active path-string copies can use `O(n⁴)` characters
in the deepest traversal; returned paths require additional output space.
Assumes a nonempty square grid containing `0`/`1`; an empty grid is not guarded.
If either endpoint is blocked, no path is returned.

## Searching

#### [aggressive_cow.cpp](../03-algorithms/searching/aggressive_cow.cpp)

Sort the stall coordinates, then binary-search the answer `d`, the minimum
distance to maximize. For a trial `d`, greedily put the first cow in the first
stall and each next cow in the earliest stall at least `d` from the last chosen
stall. This earliest-placement rule leaves at least as much room for later cows
as any other placement.

**Invariant and correctness.** Feasibility is monotone: if `d` works, every
smaller distance works. Therefore binary search can move upward after a feasible
trial and downward after an infeasible one. **Complexity:** `O(n log n +
n log(range))` time including sorting, `O(log n)` sort-stack space plus `O(1)`
feasibility state. Requires nonempty coordinates and a meaningful cow count;
the input vector is sorted in place. Returns `-1` when no trial distance works
(including more cows than stalls); the search begins at distance `1`.

#### [binary_search.cpp](../03-algorithms/searching/binary_search.cpp)

The recursive helper examines the midpoint of the inclusive interval. It returns
the midpoint if it equals the target; otherwise the sorted order proves the
target can only be in the left half or right half, so it recurses into that
half. An empty interval is the not-found base case.

**Invariant and correctness.** If the target exists, it remains inside the
current interval at every recursive call; each call discards only values that
cannot match. **Complexity:** `O(log n)` time and `O(log n)` recursion stack.
The vector must be sorted in ascending order. Empty input returns `-1`; with
duplicates, any matching index may be returned.

#### [book_allocation.cpp](../03-algorithms/searching/book_allocation.cpp)

Binary-search the smallest possible maximum pages per student. The feasibility
scan assigns consecutive books in order, opening another student whenever the
next book would exceed the trial limit. A trial fails immediately if any single
book exceeds the limit, or if the greedy assignment needs more than `m`
students.

**Invariant and correctness.** Greedy packing uses the fewest students possible
for a fixed limit because delaying a split can only fit at least as many books
in the current group. Feasibility is monotone in the limit, enabling binary
search. **Complexity:** `O(n log(sum+1))` time and `O(1)` auxiliary space.
Assumes nonnegative page counts and `n > 0`; returns `-1` when `m > n`. The
usual problem also requires at least one student and a valid allocation; these
conditions are not all explicitly checked.

#### [painter_partitions.cpp](../03-algorithms/searching/painter_partitions.cpp)

Binary-search the least maximum workload. For each trial time, scan boards in
order and give each painter the largest consecutive prefix that fits. Start the
next painter when adding a board would exceed the limit; reject limits below an
individual board length or requiring more than `m` painters.

**Invariant and correctness.** Consecutive greedy packing minimizes the number
of painters needed for a fixed time limit. If a limit is feasible, every larger
limit is feasible, so binary search narrows to the minimum. **Complexity:**
`O(n log(sum−max+1))` time, `O(1)` auxiliary space. Assumes nonempty input and
nonnegative board lengths; returns `-1` if `m > n`. As in book allocation,
valid positive painter counts are assumed rather than fully validated.

#### [peak_index_in_mountain_array.cpp](../03-algorithms/searching/peak_index_in_mountain_array.cpp)

Binary-search between the interior indices. If the midpoint exceeds both
neighbors, it is the peak. Otherwise, if its left neighbor is smaller, the
midpoint is on the rising slope and the search moves right; if not, it moves
left.

**Invariant and correctness.** The input rises strictly to one maximum and then
falls strictly; the slope comparison retains the half containing that maximum.
**Complexity:** `O(log n)` time, `O(1)` space. Requires a valid mountain with at
least three elements and a peak not at an endpoint. Invalid or too-short input
is not checked and may return `-1` or access invalid indices.

#### [search_in_rotated_sorted_array.cpp](../03-algorithms/searching/search_in_rotated_sorted_array.cpp)

At each midpoint, first test for the target. In a rotated sorted array with
distinct values, at least one half is normally sorted. The code identifies the
sorted half using its endpoints, checks whether the target lies within that
half's inclusive range, and discards the other half.

**Invariant and correctness.** The target, if present, remains in the retained
interval; each iteration removes at least half the candidates. **Complexity:**
`O(log n)` time, `O(1)` space. Assumes a nonempty array rotated from strictly
increasing order with distinct values. Duplicates can make the sorted-half
decision ambiguous, and empty input is not explicitly handled.

#### [single_element_in_sorted_array.cpp](../03-algorithms/searching/single_element_in_sorted_array.cpp)

The intended method uses the parity of the midpoint: before the singleton,
equal pairs begin at even indices; after it, their alignment shifts. Comparing
the midpoint with its neighbors identifies the singleton or selects a half
whose pair alignment still contains it.

**Invariant and correctness.** The sorted input has odd length, one singleton,
and every other value occurs exactly twice; pair alignment changes at that
unique index. **Intended complexity:** `O(log n)` time and `O(1)` space.
**Implementation caveat:** the final-index guard checks equality with the
previous value and then returns that value; it should instead recognize a
different final value. A singleton at the final index can consequently reach
an out-of-bounds neighbor access. The code also assumes a nonempty valid input.

## Sorting

#### [bubble_sort.cpp](../03-algorithms/sorting/bubble_sort.cpp)

Repeatedly compare adjacent elements and swap an inverted pair. After each
pass, the largest value not yet fixed has moved to the unsorted suffix; the
suffix therefore grows from the right. A pass with no swaps terminates early.

**Invariant and correctness.** Each pass places the maximum of the remaining
prefix into its final position; adjacent swaps preserve the relative order of
equal values, making the algorithm stable. **Complexity:** worst-case
`O(n²)`, best-case `O(n)` when already sorted, `O(1)` auxiliary space. Empty and
single-element arrays require no work.

#### [count_inversion.cpp](../03-algorithms/sorting/count_inversion.cpp)

Divide the range in half, recursively count inversions wholly in each half, and
count cross-half inversions while merging the sorted halves. When the next
right-half value is smaller than the next left-half value, it forms an inversion
with every remaining left-half element, so add `mid - i + 1`.

**Invariant and correctness.** Before merging, both halves are sorted; choosing
the smaller front value preserves sorted order, and the cross-count accounts
for exactly the left values greater than the chosen right value. **Complexity:**
`O(n log n)` time, `O(n)` peak merge storage plus `O(log n)` recursion.
Inversions are strict (`left > right`), so equal values are not counted. The
count uses `int` and may overflow for very large arrays.

#### [insertion_sort.cpp](../03-algorithms/sorting/insertion_sort.cpp)

Treat the prefix before index `i` as sorted. Save the current value, shift
larger prefix elements one place to the right, and insert the saved value in
the resulting gap.

**Invariant and correctness.** At the start of each iteration, the prefix is
sorted; shifting only values strictly greater than the current one preserves
equal-value order, and insertion extends the sorted prefix by one. **Complexity:**
worst-case `O(n²)`, best-case `O(n)`, `O(1)` auxiliary space. It is stable and
works in place; empty and single-element arrays are already sorted.

#### [merge_2_sorted_array.cpp](../03-algorithms/sorting/merge_2_sorted_array.cpp)

Merge from the end of `nums1`, comparing the last unconsumed values from both
sorted inputs and writing the larger into the last free slot. Continue copying
`nums2` if it has leftovers; any remaining `nums1` prefix is already in place.

**Invariant and correctness.** At every step, the filled suffix contains the
largest values from the two unconsumed prefixes in sorted order. Filling
backward prevents overwriting unread values in `nums1`. **Complexity:**
`O(m+n)` time and `O(1)` auxiliary space. Requires `nums1` to have at least
`m+n` slots and both indicated prefixes to be sorted; `n == 0` needs no writes.

#### [merge_sort.cpp](../03-algorithms/sorting/merge_sort.cpp)

Recursively split each interval in half until it contains at most one element,
then merge the two sorted halves with two forward pointers and copy the merged
sequence back into the original range.

**Invariant and correctness.** A one-element range is sorted; merging sorted
halves yields a sorted parent range. Choosing from the left on equal values
preserves stability. **Complexity:** `O(n log n)` time, `O(n)` temporary
storage and `O(log n)` recursion stack. The sort is stable; an empty range
returns immediately.

#### [next_permutation.cpp](../03-algorithms/sorting/next_permutation.cpp)

Scan backward to find the rightmost pivot with `nums[pivot] < nums[pivot+1]`.
Swap it with the rightmost suffix element greater than it, then reverse the
suffix. If no pivot exists, the sequence is nonincreasing and reversing the
whole vector wraps to its first permutation.

**Invariant and correctness.** The suffix after the pivot is descending, hence
already the largest arrangement for that prefix. The rightmost greater value
is the smallest feasible successor; reversing afterward makes the suffix
minimal, producing the immediate next lexicographic sequence. **Complexity:**
`O(n)` time, `O(1)` extra space. Duplicates are supported; empty and fully
descending inputs are handled.

#### [quick_sort.cpp](../03-algorithms/sorting/quick_sort.cpp)

Lomuto partitioning chooses the final element as pivot, moves every value no
greater than it to the left, places the pivot at the boundary, and recursively
sorts the two sides.

**Invariant and correctness.** After partition, all values left of the pivot
are `<= pivot`, all values right are `> pivot`, and the pivot is in its final
sorted position. **Complexity:** average `O(n log n)` time and stack space
`O(log n)`; worst-case `O(n²)` time and `O(n)` stack. It sorts in place but is
not stable. Already sorted, reverse-sorted, or all-equal inputs can produce
highly unbalanced partitions with this fixed last-element pivot.

#### [selection_sort.cpp](../03-algorithms/sorting/selection_sort.cpp)

For each position, scan the remaining suffix for its smallest value and swap
that value into the current position. The sorted prefix grows by one each pass.

**Invariant and correctness.** At index `i`, the prefix contains the `i`
smallest values in final order; choosing the suffix minimum makes the next
position correct. **Complexity:** `O(n²)` comparisons in best, average, and
worst cases; `O(1)` auxiliary space. It is generally not stable because a swap
can move equal values past one another. Empty and singleton arrays are safe.

#### [sort_arrays_0_1_2.cpp](../03-algorithms/sorting/sort_arrays_0_1_2.cpp)

The Dutch-national-flag scan maintains `low`, `mid`, and `high`. A zero at
`mid` swaps into the low region and advances both pointers; a one advances
`mid`; a two swaps into the high region and shrinks the unknown region without
advancing `mid`, because the swapped-in value still needs inspection.

**Invariant and correctness.** `[0, low)` contains zeros, `[low, mid)` ones,
`(high, n)` twos, and `[mid, high]` is unclassified. Each branch preserves
these regions and reduces the unknown interval. **Complexity:** `O(n)` time,
`O(1)` space. Assumes `n` matches the vector size and all values are 0, 1, or
2; any other value is treated like a 2.

## LeetCode solutions

## Arrays

#### [container_with_most_water.cpp](../04-problem-solving/leetcode/arrays/container_with_most_water.cpp)

Start with the outermost pair of vertical lines. Their area is the distance
between them times the shorter height. Record the best area, then move the
pointer at the shorter line inward; moving the taller line cannot improve the
limiting height and only reduces width.

**Invariant and correctness.** Every discarded pair involving the shorter
boundary has no greater height and less width than the current pair, so it
cannot beat the recorded candidate. **Complexity:** `O(n)` time, `O(1)` space.
Assumes nonnegative heights; fewer than two lines yields area zero. This method
does not modify the vector.

#### [find_duplicate_number.cpp](../04-problem-solving/leetcode/arrays/find_duplicate_number.cpp)

Interpret each array value as the next index in a functional graph. Floyd's
algorithm first advances a slow pointer by one edge and a fast pointer by two
until they meet in the cycle. Reset slow to index zero, then advance both one
edge at a time; their next meeting is the cycle entrance, which is the duplicate.

**Invariant and correctness.** The duplicate creates multiple incoming links
and therefore a cycle reachable from index zero; Floyd's distance argument
locates that cycle's entry. **Complexity:** `O(n)` time, `O(1)` space; input is
unchanged. Requires `n+1` values drawn from `[1,n]` with at least one repeated
value, as in the problem. Invalid indices or a missing duplicate break the
argument.

#### [find_missing_and_repeated_values.cpp](../04-problem-solving/leetcode/arrays/find_missing_and_repeated_values.cpp)

Scan the `n × n` grid, summing values and tracking seen values in an
`unordered_set`. The first value already present is the repeated value `a`.
The expected sum of `1..n²` is `n²(n²+1)/2`; the missing value is
`expected + a − actual`.

**Invariant and correctness.** Under the promise that exactly one number is
repeated once and exactly one is missing, the actual sum is the expected sum
minus the missing value plus one extra copy of `a`, so rearranging yields the
missing value. **Complexity:** `O(n²)` expected time and `O(n²)` set space.
Assumes a square grid with values in `1..n²` and exactly one repeat/missing
pair. The `int` sum can overflow outside normal problem constraints.

#### [find_missing_and_repeated_values_frequency.cpp](../04-problem-solving/leetcode/arrays/find_missing_and_repeated_values_frequency.cpp)

Count occurrences in a vector indexed by each value. Scan indices `1..n²`;
frequency two identifies the repeated value, and frequency zero identifies the
missing one.

**Invariant and correctness.** Each grid value contributes to exactly one
frequency slot, so the two exceptional frequencies directly encode the
answer. **Complexity:** `O(n²)` time and `O(n²)` extra space. Assumes a square
grid containing values from `1` through `n²`, with one repeated and one
missing. Unlike the set/sum variant, this does not depend on sum arithmetic;
invalid out-of-range values would index outside the count vector.

#### [four_sum.cpp](../04-problem-solving/leetcode/arrays/four_sum.cpp)

Sort the input, fix two indices, then use two pointers to search the remaining
suffix for a pair that completes the target sum. Move the left pointer when
the sum is low and the right pointer when high. On a match, record the
quadruplet, move both pointers, and skip duplicate choices for the fixed
indices and left pointer.

**Invariant and correctness.** Sorting makes the sum monotone as either inner
pointer moves and groups duplicates together; skipping repeated choices avoids
emitting identical value quadruplets. **Complexity:** `O(n³)` time,
`O(1)` auxiliary space excluding results. Sorting mutates the input. The sum is
computed as `long long` to reduce overflow risk; assumes the target and values
fit their declared types.

#### [gas_station.cpp](../04-problem-solving/leetcode/arrays/gas_station.cpp)

Track total gas, total cost, and the current tank from a tentative start. If
the tank becomes negative at station `i`, no start at or before `i` can reach
past `i`, so choose `i+1` and reset the tank. At the end, return that candidate
only if total gas covers total cost.

**Invariant and correctness.** A negative running balance rules out every
candidate in the failed segment; the global sum is necessary and sufficient
for some circular start to exist. **Complexity:** `O(n)` time and `O(1)` space.
Assumes equal-length, nonempty gas/cost arrays and nonnegative values; integer
totals should fit `int`. Returns `-1` when total gas is insufficient.

#### [majority_element.cpp](../04-problem-solving/leetcode/arrays/majority_element.cpp)

Boyer–Moore voting selects a candidate by incrementing a count for a matching
value and decrementing it for a different one; when the count reaches zero,
the next value becomes candidate. A second pass counts the candidate and
returns it only if it occurs more than `n/2` times.

**Invariant and correctness.** Each cancellation removes one occurrence of
two distinct values; a strict majority cannot be fully canceled, so it remains
the candidate. The verification pass makes the method correct even when a
majority is not promised. **Complexity:** `O(n)` time, `O(1)` space. Empty
input returns `-1`; the sentinel `-1` may also be a legitimate value, so callers
must interpret it as “no majority” only in context.

#### [maximum_subarray_sum.cpp](../04-problem-solving/leetcode/arrays/maximum_subarray_sum.cpp)

Kadane's scan adds each value to a running sum and updates the best sum seen.
If the running sum becomes negative, reset it to zero because extending any
future subarray with that prefix would only make it worse.

**Invariant and correctness.** After processing index `i`, `cursum` is the
best nonnegative-sum suffix ending at `i` (or zero when every such suffix is
negative); `maxsum` is the best subarray encountered, including all-negative
arrays. **Complexity:** `O(n)` time, `O(1)` space. The implementation assumes
nonempty input: empty input returns `INT_MIN`. Sums must fit `int`.

#### [product_of_array_except_self.cpp](../04-problem-solving/leetcode/arrays/product_of_array_except_self.cpp)

The first pass stores in `ans[i]` the product strictly to the left of `i`.
The reverse pass maintains a suffix product strictly to the right and multiplies
it into each answer. No division is used, so zero values are handled naturally.

**Invariant and correctness.** At the reverse-pass step, `ans[i]` is the
left-product and `suffix` is the right-product; their product includes every
element except `nums[i]`. **Complexity:** `O(n)` time and `O(1)` auxiliary
space beyond the returned vector. Empty and singleton vectors work. Integer
products are assumed to fit the problem's numeric constraints.

#### [sliding_window_maximum.cpp](../04-problem-solving/leetcode/arrays/sliding_window_maximum.cpp)

Maintain a deque of array indices with decreasing values from front to back.
Before adding an index, remove smaller-or-equal values at the back because the
newer value dominates them for all future windows. Remove indices that have
fallen outside the current window; the front is then the maximum.

**Invariant and correctness.** Every stored index is in the active window and
no later stored value is larger than an earlier one, so the front is the
largest active value. Each index enters and leaves at most once.
**Complexity:** `O(n)` time and `O(k)` deque space, excluding the result.
Requires `1 <= k <= nums.size()`; the implementation is not guarded for
invalid window sizes.

#### [stock_buy_and_sell.cpp](../04-problem-solving/leetcode/arrays/stock_buy_and_sell.cpp)

Scan prices once while tracking the lowest price seen so far and the best
profit found by selling at the current price. Update the minimum after
evaluating the current sale, ensuring a buy precedes its sell.

**Invariant and correctness.** For every sale day, the minimum stored price
is the cheapest legal earlier buy, so that day's maximum profit is considered.
Taking the best across all days yields the optimal one-transaction profit.
**Complexity:** `O(n)` time, `O(1)` space. Assumes at least one price because
the code initializes from `prices[0]`; decreasing prices correctly return zero.

#### [subarray_sum_equals_k.cpp](../04-problem-solving/leetcode/arrays/subarray_sum_equals_k.cpp)

Build prefix sums, then scan them while a hash map records how many earlier
prefixes have each sum. At prefix `P[j]`, count a subarray beginning at zero
when `P[j] == k`; also add the number of earlier prefixes equal to `P[j]-k`.
Insert the current prefix only after querying it, which keeps counted ranges
nonempty.

**Invariant and correctness.** A subarray sum from after prefix `P[i]` through
`j` is `P[j]-P[i]`; therefore it equals `k` exactly when `P[i]=P[j]-k`.
**Complexity:** `O(n)` expected time, `O(n)` extra space. Assumes nonempty input
because `prefixSum[0]` is assigned directly. Negative values are supported;
prefix and answer counts must fit `int`.

#### [three_sum.cpp](../04-problem-solving/leetcode/arrays/three_sum.cpp)

Sort the values, fix each possible first value, and scan the remainder with
two pointers. If the triple sum is below zero, advance the left pointer; if
above zero, retreat the right pointer; on zero, record the triple and skip
duplicate values.

**Invariant and correctness.** For a fixed first value, sorted order makes
pointer movement adjust the sum in the required direction. Skipping repeated
first and left values avoids duplicate triplets. **Complexity:** `O(n²)` time
and `O(1)` auxiliary space excluding results. Sorting mutates the input.
Assumes sums fit `int`; arrays shorter than three simply yield no triplets.

#### [trapping_rain_water.cpp](../04-problem-solving/leetcode/arrays/trapping_rain_water.cpp)

The two-pointer method tracks maximum heights seen from both ends. At each
step, the side with the smaller maximum is settled: its water level is bounded
by that maximum, so add `max-so-far - height` and move that pointer. The
alternative builds left- and right-maximum arrays, then adds
`min(leftMax,rightMax)-height` at each index.

**Invariant and correctness.** A cell's water is limited by the shorter of
its tallest left and right boundaries; the two-pointer comparison determines
which side's limiting boundary is already known. **Complexity:** both methods
take `O(n)` time; two pointers use `O(1)` auxiliary space, prefix maxima use
`O(n)`. Heights must be nonnegative. The two-pointer method handles empty
input; `trapWithPrefixMax` assumes nonempty input.

#### [two_sum.cpp](../04-problem-solving/leetcode/arrays/two_sum.cpp)

Scan left to right with a hash map from value to its most recent prior index.
For each value, look for `target - value` before inserting the current value;
if found, return the current and stored indices.

**Invariant and correctness.** Before processing index `i`, the map contains
only earlier values, so a match always uses two distinct positions and every
possible earlier complement is available. **Complexity:** `O(n)` expected
time, `O(n)` extra space. Returns an empty vector if no pair exists; the sample
program assumes a solution and indexes the result without checking. Integer
subtraction must not overflow.

## Design

#### [lru_cache.cpp](../04-problem-solving/leetcode/design/lru_cache.cpp)

The hash map provides average constant-time key lookup, while a doubly linked
list orders entries from most recently used after `head` to least recently
used before `tail`. `get` returns `-1` on a miss; on a hit it unlinks and
reinserts the node at the front. `put` replaces an existing node, evicts the
tail's predecessor when full, and adds the new node at the front.

**Invariant and correctness.** The map points to every live list node exactly
once, and list order is recency order; moving every successful access to the
front makes the tail predecessor the least recently used entry. **Complexity:**
average `O(1)` for `get`/`put`, `O(capacity)` storage. Capacity must be
positive: at capacity zero, `put` attempts to evict the head sentinel and
dereferences a null link. `get` also assumes the result `-1` is not a valid
cached value. Copying is disabled to avoid shallow pointer ownership.

#### [my_queue_using_stacks.cpp](../04-problem-solving/leetcode/design/my_queue_using_stacks.cpp)

To push, transfer all of `s1` to `s2`, push the new item onto `s1`, then restore
the old items. This keeps the oldest queue item at `s1.top()`. `pop` removes
that top item; `peek` reads it; `empty` checks `s1`.

**Invariant and correctness.** After every push, `s1`'s top is the earliest
inserted, unremoved value, so stack top implements queue front and FIFO order.
**Complexity:** `push` is `O(n)`; `pop`, `peek`, and `empty` are `O(1)`;
storage is `O(n)`. `pop` and `peek` require a nonempty queue and are not
guarded against underflow.

#### [my_stack_using_queues.cpp](../04-problem-solving/leetcode/design/my_stack_using_queues.cpp)

On `push`, move all elements of `q1` to `q2`, enqueue the new value in `q1`,
then move the old elements back. The newly pushed value is consequently always
at the front; `pop` dequeues it, `top` reads it, and `empty` tests `q1`.

**Invariant and correctness.** Reordering after each insertion keeps the most
recently pushed unremoved value at the front, implementing LIFO semantics with
FIFO queues. **Complexity:** `push` is `O(n)`; `pop`, `top`, and `empty` are
`O(1)`; storage is `O(n)`. `pop` and `top` require a nonempty stack.

## Math

#### [count_primes.cpp](../04-problem-solving/leetcode/math/count_primes.cpp)

Use the Sieve of Eratosthenes: visit each candidate `i` below `n`; if it is
still marked prime, count it and mark its multiples starting at `i*i` as
composite. Starting at the square avoids re-marking smaller multiples already
handled by earlier primes.

**Invariant and correctness.** Before `i` is reached, any composite `i` has
already been marked by a prime factor smaller than `i`; thus every remaining
marked candidate is prime. **Complexity:** `O(n log log n)` time and `O(n)`
space. Counts primes strictly less than `n`; `n <= 2` returns zero. Assumes
nonnegative `n` and values small enough that `i*i` does not overflow `int`.

#### [power.cpp](../04-problem-solving/leetcode/math/power.cpp)

Binary exponentiation repeatedly squares the base and halves the exponent.
When the current exponent is odd, multiply the accumulated answer by the
current base. For a negative exponent, invert the base and use the absolute
exponent; exponent zero leaves the answer at one.

**Invariant and correctness.** At each iteration,
`answer × x^(remaining exponent)` equals the original requested power; taking
an odd factor into `answer` and squaring the base preserves that value.
**Complexity:** `O(log |n|)` time and `O(1)` space. A zero base with a negative
exponent is undefined mathematically. **Implementation caveat:** `binform` is
declared `long`; on Windows, `long` is commonly 32-bit, so negating
`INT_MIN` overflows. Floating-point overflow and underflow are also possible.

## Recursion and backtracking

#### [check_valid_knight_tour.cpp](../04-problem-solving/leetcode/recursion/check_valid_knight_tour.cpp)

Starting at `(0,0)` with expected move number zero, check that the current
cell contains the expected value. If it is the last move, succeed; otherwise
recursively try all eight legal knight offsets with the next expected value.
The recursive calls only continue through cells numbered consecutively.

**Invariant and correctness.** At recursion depth `v`, the position must hold
grid value `v`; a successful chain therefore spells a complete legal knight
tour in the grid's numbering. **Complexity:** `O(n²)` time and `O(n²)` stack
under the problem's promise that all values `0..n²−1` occur exactly once;
without unique values, the eager evaluation of all eight branches can be
exponential. Requires a nonempty square grid and start value zero; shape and
permutation validity are not checked separately.

#### [combination_sum.cpp](../04-problem-solving/leetcode/recursion/combination_sum.cpp)

After sorting candidates, recursively consider the current value. The code
branches into using it once and advancing, reusing it without advancing the
index, or skipping it; reaching target zero records the current combination.
A set suppresses duplicate result vectors when the candidate list contains
duplicates.

**Invariant and correctness.** The combination vector contains exactly the
chosen values and the target is the remaining sum; each branch accounts for
using or omitting the current candidate, and retaining the index permits
unlimited reuse. **Complexity:** exponential search in candidate count/target,
plus storage/copying for unique results; recursion depth is bounded by the
number of selected positive values. Assumes positive candidates and a
nonnegative target—zero or negative candidates can prevent termination. The
candidate vector is sorted in place; target zero returns the empty combination.

#### [fibonacci_number.cpp](../04-problem-solving/leetcode/recursion/fibonacci_number.cpp)

Return `n` for the base cases zero and one; otherwise recursively add
`fib(n-1)` and `fib(n-2)`. The recursion tree repeatedly computes the same
smaller Fibonacci values.

**Invariant and correctness.** The recurrence `F(n)=F(n−1)+F(n−2)` with
`F(0)=0` and `F(1)=1` is the defining sequence, so induction gives the correct
value for nonnegative `n`. **Complexity:** `O(φⁿ)` time (often bounded as
`O(2ⁿ)`) due to repeated work and `O(n)` call-stack space. It is not `O(n)` as
the source comment suggests. Negative input has no terminating base case;
large results can overflow `int`.

#### [n_queens.cpp](../04-problem-solving/leetcode/recursion/n_queens.cpp)

Place exactly one queen in each row. For each column in the current row, scan
the row, column, and upper diagonals for conflicts; if safe, place a queen,
recurse to the next row, then remove it. Reaching row `n` records a complete
board.

**Invariant and correctness.** At recursion depth `row`, all earlier rows have
one mutually nonattacking queen; checking the current candidate against them
preserves that condition, and trying every safe column enumerates every
solution. **Complexity:** `O(n·n! + S·n²)` with `S` solutions, including board
copies; working board and recursion use `O(n²)` space, excluding results.
`n=0` produces one empty board; the intended input is a positive board size.

#### [palindrome_partitioning.cpp](../04-problem-solving/leetcode/recursion/palindrome_partitioning.cpp)

At each call, try every nonempty prefix of the remaining string. Reverse a
copy to test whether that prefix is a palindrome; if so, append it to the
current partition, recurse on the suffix, then backtrack. An empty remainder
completes one partition.

**Invariant and correctness.** The current list consists only of palindromic
pieces covering the consumed prefix; trying every palindromic next prefix
enumerates each valid cut pattern exactly once. **Complexity:** worst-case
`O(n²·2ⁿ)` work for repeated substring creation and reversal checks; output
itself can contain `Θ(n·2ⁿ)` characters. Passing suffix strings by value can
use `O(n²)` auxiliary characters along a deepest recursion path. Empty string
returns one empty partition.

#### [permutations.cpp](../04-problem-solving/leetcode/recursion/permutations.cpp)

At index `idx`, swap each remaining element into that position and recurse on
the suffix. When `idx` reaches the array length, copy the arrangement into the
answer; swap back after each branch to restore the caller's array.

**Invariant and correctness.** Positions before `idx` are fixed to one
particular prefix, and every remaining element is tried once as the next
choice, so all permutations are generated. **Complexity:** `O(n·n!)` time
including copying results and `O(n)` recursion stack. Duplicate input values
produce duplicate permutations because no duplicate-skip rule is used. Empty
input yields one empty permutation; the input is restored after the call.

#### [subset.cpp](../04-problem-solving/leetcode/recursion/subset.cpp)

For each index, branch once with the value included and once with it excluded.
When all indices have been decided, append the current selection to the result.
Backtracking removes the included value before exploring exclusion.

**Invariant and correctness.** At index `i`, the working vector contains
exactly the chosen values from positions before `i`; the binary decisions
cover every subset of indexed elements. **Complexity:** `O(n·2ⁿ)` time
including output copies, `O(n)` recursion/working space excluding results.
Duplicate values at different indices can lead to repeated value-identical
subsets; an empty input yields one empty subset.

#### [subset2.cpp](../04-problem-solving/leetcode/recursion/subset2.cpp)

Sort the array first. At each index, explore inclusion, then backtrack and skip
the entire run of equal values for the exclusion branch. This ensures that
equivalent choices from duplicate positions are not explored as separate
subsets.

**Invariant and correctness.** For each run of equal values, the recursion
chooses a multiplicity from zero through the run length exactly once; sorting
makes the run contiguous. **Complexity:** `O(n log n + n·2ⁿ)` time in the
worst case and `O(n)` working/recursion space excluding results. Sorting
modifies the input. Empty input returns one empty subset.

#### [sudoku_solver.cpp](../04-problem-solving/leetcode/recursion/sudoku_solver.cpp)

Walk cells in row-major order, skipping filled cells. For each empty cell, try
digits `'1'` through `'9'`; a candidate is safe only when absent from its row,
column, and 3×3 box. Place it and recurse; if the continuation fails, restore
the cell to `'.'`. Reaching row nine means the board is solved.

**Invariant and correctness.** Every assigned digit respects all three Sudoku
constraints, and every possible legal digit is tried before backtracking, so
the search finds a solution if one exists. **Complexity:** `O(9·9^E)` worst
case for `E` empty cells (with constant-size safety checks), `O(E)` recursion
space. Assumes a 9×9 board with valid givens. `solveSudoku` discards the helper's
boolean, so an unsolvable board is left restored rather than reporting failure.

## Strings

#### [first_unique_character_in_a_string.cpp](../04-problem-solving/leetcode/strings/first_unique_character_in_a_string.cpp)

Count each character in a hash map and queue the index of its first occurrence.
After each character is processed, repeatedly remove the queue front while
that character's count exceeds one. The front that remains is the earliest
character still known to be unique.

**Invariant and correctness.** The queue preserves first-occurrence order;
any repeated character is eventually discarded when it reaches the front,
so the first remaining index is the first non-repeating character. **Complexity:**
`O(n)` expected time, `O(n)` space. Empty input and strings with no unique
character return `-1`; the hash map supports the full `char` value domain.

## Trees

#### [binary_search_tree_iterator.cpp](../04-problem-solving/leetcode/trees/binary_search_tree_iterator.cpp)

The iterator's stack stores the path to the next inorder node. Construction
pushes the root's entire left spine. `next` pops the smallest pending node,
then pushes the left spine of its right subtree; `hasNext` tests whether any
nodes remain.

**Invariant and correctness.** Stack order always makes its top the next
unvisited node in inorder: after visiting a node, only its right subtree can
follow it, beginning at that subtree's leftmost node. **Complexity:** `next`
is `O(1)` amortized (`O(h)` worst-case for one call), `hasNext` is `O(1)`,
and storage is `O(h)`. `next` assumes `hasNext()` is true. Inorder is sorted
only when the input tree satisfies the BST ordering.

#### [binary_tree_inorder_traversal.cpp](../04-problem-solving/leetcode/trees/binary_tree_inorder_traversal.cpp)

Morris traversal visits a node immediately if it has no left child. Otherwise,
find the rightmost node in its left subtree. If that predecessor has no right
link, temporarily thread it to the current node and descend left. If the
thread already exists, remove it, visit the current node, and go right.

**Invariant and correctness.** A temporary predecessor thread remembers the
return path without a stack; removing each thread restores the original tree.
The visit occurs between the left and right subtrees, which is inorder.
**Complexity:** `O(n)` time and `O(1)` auxiliary space, excluding the output.
The tree is temporarily modified during the call; it must not be concurrently
observed or mutated.

#### [binary_tree_paths.cpp](../04-problem-solving/leetcode/trees/binary_tree_paths.cpp)

Depth-first search carries a string beginning with the root value. For each
existing child, append `"->"` and that child's value, then recurse. When a
node has no children, add the accumulated string as one root-to-leaf path.

**Invariant and correctness.** At each call the path string names exactly the
root-to-current-node route; only leaves are emitted, so every result is a
complete root-to-leaf path. **Complexity:** `O(n·h)` path construction/copying
for `n` nodes and height `h`, plus output storage. Because strings are passed
by value, active path copies can occupy `O(h²)` characters in a deep tree.
Null root returns an empty list; negative node values are formatted normally.

#### [construct_binary_search_tree_from_preorder_traversal.cpp](../04-problem-solving/leetcode/trees/construct_binary_search_tree_from_preorder_traversal.cpp)

Consume preorder values in order under an upper bound. If the next value
exceeds the bound, it belongs to a later subtree and is left unconsumed.
Otherwise create it, recursively build its left subtree with the node value
as bound, then build its right subtree with the inherited bound.

**Invariant and correctness.** The input cursor always points to the next
unassigned preorder value; the bound keeps each left subtree below its
ancestor, while preorder ordering routes subsequent values into the proper
right subtree. **Complexity:** `O(n)` time and `O(h)` recursion space, excluding
the `O(n)` tree. Assumes a valid preorder and distinct keys as in the problem;
the `>` comparison accepts an equal key into a left subtree, so duplicate-key
policy is not consistently enforced. Empty preorder returns null.

#### [construct_binary_tree_from_preorder_and_inorder_traversal.cpp](../04-problem-solving/leetcode/trees/construct_binary_tree_from_preorder_and_inorder_traversal.cpp)

The next preorder value is the current subtree root. Find it in the current
inorder interval: values before it form the left subtree, values after it form
the right subtree. Recursively build those intervals while advancing the
shared preorder index.

**Invariant and correctness.** Preorder identifies each subtree's root first;
inorder uniquely partitions its left and right contents. Applying that split
recursively reconstructs the original tree. **Complexity:** `O(n²)` worst-case
time from repeated linear searches (`O(n log n)` for balanced partitions),
`O(h)` recursion space excluding output. Requires equal-length, consistent
traversals with unique values; empty traversals return null.

#### [convert_sorted_array_to_binary_search_tree.cpp](../04-problem-solving/leetcode/trees/convert_sorted_array_to_binary_search_tree.cpp)

For each inclusive array interval, choose its midpoint as the root, recursively
build the left interval as its left child and the right interval as its right
child. Stop when the interval is empty.

**Invariant and correctness.** Sorted order places all values before the
midpoint below the root and all values after it above the root; midpoint
splitting keeps the subtree sizes as balanced as possible. **Complexity:**
`O(n)` time and `O(log n)` recursion stack for the balanced tree, excluding
the `O(n)` output nodes. Assumes sorted input; duplicates can violate a strict
BST convention. Empty input returns null.

#### [diameter_of_binary_tree.cpp](../04-problem-solving/leetcode/trees/diameter_of_binary_tree.cpp)

Postorder recursion computes each node's left and right subtree heights. The
longest path passing through that node has `leftHeight + rightHeight` edges;
update the shared maximum, then return one plus the larger height to the
parent.

**Invariant and correctness.** Every tree path has a highest node where its
two sides meet; at that node its length is the sum of the two child heights.
Evaluating every node therefore considers the tree's diameter. **Complexity:**
`O(n)` time and `O(h)` recursion space. The result counts edges, not nodes;
empty and single-node trees return zero. The answer state is reset on each call.

#### [flatten_binary_tree_to_linked_list.cpp](../04-problem-solving/leetcode/trees/flatten_binary_tree_to_linked_list.cpp)

Traverse in reverse preorder: right subtree, then left subtree, then current
node. Maintain `nextright`, the already-flattened successor. Clear each node's
left pointer, link its right pointer to `nextright`, and make it the new
successor.

**Invariant and correctness.** When a node is processed, its right pointer
becomes the root of the already-built preorder suffix; reverse traversal
therefore links the full sequence in preorder without losing children.
**Complexity:** `O(n)` time and `O(h)` recursion space; rearrangement is in
place. Null input is safe. The helper state is reset before each call.

#### [kth_smallest_element_in_a_bst.cpp](../04-problem-solving/leetcode/trees/kth_smallest_element_in_a_bst.cpp)

Visit the BST in inorder (left, node, right), counting visited nodes. When the
count reaches `k`, return that node's value and propagate it upward to stop
the traversal.

**Invariant and correctness.** Inorder traversal of a BST visits values in
nondecreasing order, so its `k`th visited node is the `k`th smallest.
**Complexity:** `O(h+k)` time until the answer and `O(h)` recursion space.
Requires a valid BST and `1 <= k <= node count`. **Implementation caveat:**
`-1` is used as the “not found” sentinel, so a real kth value of `-1` is
indistinguishable from failure and can cause an ancestor to return the wrong
value.

#### [lowest_common_ancestor_of_a_binary_tree.cpp](../04-problem-solving/leetcode/trees/lowest_common_ancestor_of_a_binary_tree.cpp)

Return null for a null subtree and return the current node if it matches either
query. Otherwise recurse into both children. If both sides report a match, the
current node is the lowest common ancestor; if only one reports a match,
propagate that node upward.

**Invariant and correctness.** A subtree reports the query node it contains,
or null if it contains neither; the first node whose left and right branches
report separately is their lowest common ancestor. **Complexity:** `O(n)` time
and `O(h)` recursion space. The problem guarantees both targets exist and
values are unique. This implementation compares values rather than pointer
identity and does not verify that both targets exist; with a missing target it
may return the one that was found.

#### [lowest_common_ancestor_of_a_bst.cpp](../04-problem-solving/leetcode/trees/lowest_common_ancestor_of_a_bst.cpp)

Compare both target values with the current root. If both are smaller, recurse
left; if both are larger, recurse right. Otherwise the root lies between them
or equals one target and is their lowest common ancestor.

**Invariant and correctness.** BST ordering directs both targets into one
child subtree until they diverge; their first split point (or target itself)
is the lowest node containing both. **Complexity:** `O(h)` time and `O(h)`
recursive stack space. Requires a valid BST and both targets present; it uses
node values, so distinct keys are assumed. If a target is absent, a split may
still be returned without proving membership.

#### [maximum_width_of_binary_tree.cpp](../04-problem-solving/leetcode/trees/maximum_width_of_binary_tree.cpp)

Breadth-first search assigns each node the index it would have in a complete
binary tree (`2i+1` for left and `2i+2` for right). At each level, width is the
last queued index minus the first plus one, counting gaps between actual nodes.

**Invariant and correctness.** Complete-tree indices preserve the conceptual
positions of missing nodes, so endpoint distance counts the full level width,
not merely the number of present nodes. **Complexity:** `O(n)` time and up to
`O(n)` queue space. Null root returns zero. The code uses `unsigned long long`
indices without per-level normalization; a very deep sparse tree can overflow
even when its actual width is small. The final width is cast to `int`.

#### [minimum_difference_between_bst_nodes.cpp](../04-problem-solving/leetcode/trees/minimum_difference_between_bst_nodes.cpp)

Traverse inorder while retaining the previously visited node. Since BST inorder
is sorted, compare each value only with its predecessor and keep the smallest
difference found.

**Invariant and correctness.** In a sorted sequence the minimum difference
between any two values occurs between adjacent values; inorder enumerates that
sequence, so predecessor comparisons suffice. **Complexity:** `O(n)` time and
`O(h)` recursion space. Assumes a BST with at least two nodes as required by
the usual problem; fewer nodes leave the result `INT_MAX`. The difference is
stored as `int` and can overflow for unrestricted extreme node values.

#### [populating_next_right_pointers_in_each_node.cpp](../04-problem-solving/leetcode/trees/populating_next_right_pointers_in_each_node.cpp)

Process one level using its existing `next` links. For each parent, link its
left child to its right child, then link its right child to the next parent's
left child (or null at the level boundary). Move down through the leftmost
child to process the next level.

**Invariant and correctness.** Before a level is processed, its nodes already
form a left-to-right `next` chain; using that chain connects every child pair
and every adjacent parent pair without a queue. **Complexity:** `O(n)` time,
`O(1)` auxiliary space. Requires a perfect binary tree: the loop and child
links assume every internal node has both children. Null input returns null;
rightmost child links are explicitly set to null.

#### [recover_binary_search_tree.cpp](../04-problem-solving/leetcode/trees/recover_binary_search_tree.cpp)

Inorder traversal should produce sorted values. On each inversion where
`prev->val > current->val`, save `prev` as the first misplaced node on the
first inversion and update the second candidate to `current`. After traversal,
swap their values.

**Invariant and correctness.** Swapping two misplaced values creates one
inorder inversion when the nodes are adjacent and two when separated; the
first inversion's previous node and the last inversion's current node are the
two values to restore. **Complexity:** `O(n)` time and `O(h)` recursion space,
with `O(1)` tracking state. Assumes exactly two values were swapped in an
otherwise valid BST; a valid tree or malformed input leaves it unchanged.

#### [same_tree.cpp](../04-problem-solving/leetcode/trees/same_tree.cpp)

If either current node is null, the subtrees match only if both are null.
Otherwise recursively compare corresponding left and right children and
require equal current values.

**Invariant and correctness.** Two trees are identical exactly when their
roots agree in both null structure and value and their corresponding child
trees are identical; recursion checks each condition. **Complexity:** `O(n)`
for similarly sized trees (more generally proportional to paired nodes),
`O(h)` recursion space. Empty trees compare equal. Both child calls are made
even if the left result is false, so mismatches do not short-circuit traversal.

#### [subtree_of_another_tree.cpp](../04-problem-solving/leetcode/trees/subtree_of_another_tree.cpp)

At each node in the main tree whose value matches `subRoot`'s root, compare the
two trees recursively for identical values and structure. If that fails,
search the main tree's left and right subtrees.

**Invariant and correctness.** A matching subtree must be rooted at some node
of the main tree; exhaustive candidate-root search plus exact structural
comparison checks each possibility. **Complexity:** `O(n·m)` worst-case time
for `n` main-tree nodes and `m` candidate nodes, with `O(h_root+h_sub)` nested
recursion space. Empty-root cases follow the code's `root == subRoot` rule:
an empty `subRoot` with a nonempty main tree returns false. Node values and
shape must match exactly.

#### [validate_binary_search_tree.cpp](../04-problem-solving/leetcode/trees/validate_binary_search_tree.cpp)

Recursively carry strict lower and upper node bounds. A node must be greater
than its lower bound and less than its upper bound; pass the current node as
the upper bound to the left child and as the lower bound to the right child.

**Invariant and correctness.** Every ancestor constrains all descendants, not
just immediate children; propagating the full interval catches values placed
in the wrong deeper subtree. **Complexity:** `O(n)` time and `O(h)` recursion
space. Strict comparisons reject duplicates; null trees are valid. Using node
bounds rather than numeric sentinels correctly supports `INT_MIN` and
`INT_MAX`.
