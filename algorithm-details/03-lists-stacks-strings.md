# Linked Lists, Stacks, Queues, and Strings

This guide explains each source in the linked-list, stack/queue, and string
folders. It describes the implementation as written, including relevant
preconditions and edge cases. Complexity excludes the input unless noted.

## Linked lists

### [basics.cpp](../02-data-structures/linked-lists/basics.cpp)

The `list` class is a singly linked list with `head` and `tail` pointers.
`push_front` links a new node before the old head; `push_back` links it after
the tail. Keeping both endpoints makes these insertions O(1). `pop_front`
advances the head and deletes the old first node, resetting the tail when the
list becomes empty. `pop_back` searches for the node immediately before the
tail, unlinks and deletes the old tail, and therefore takes O(n) time.

`insert(val, pos)` treats `pos` as a zero-based index: position zero delegates
to `push_front`; other positions walk to the preceding node and splice the new
node after it. `search` scans from the head and returns the first matching
index or `-1`; `print` follows `next` links until null.

**Invariant and limitations.** Every node is reachable from `head`, the final
node's `next` is null, and `tail` should identify that final node. The
implementation does not update `tail` when `insert` appends at the end, so a
later `push_back` can link from a stale tail and lose nodes. The class also
does not define a destructor or copy behavior, so remaining nodes leak at
program exit and compiler-generated copies would shallow-copy owning pointers.
Search and printing take O(n); front insertion/deletion take O(1); back
insertion is O(1), while back deletion and indexed insertion are O(n). Storage
is O(n).

### [circular_linked_list.cpp](../02-data-structures/linked-lists/circular_linked_list.cpp)

This singly linked list uses a circular invariant: `tail->next` points to
`head` rather than null. Inserting at the head links the new node to the
previous head and redirects `tail->next`; inserting at the tail links the old
tail to the new node, then points the new tail back to the head. These
insertions are O(1). `print` handles an empty list separately, then starts at
the head and stops when it returns to that same node; a normal null-terminated
loop would never end.

**Edge-case bug.** Both deletion methods use `else if (head == NULL)` after
already checking `head == NULL`. That branch can never run; it was evidently
intended to detect a one-node list with `head == tail`. Deleting the sole node
therefore leaves dangling `head` and `tail` pointers. Correct single-node
deletion must clear both pointers. Deleting the head or tail otherwise takes
O(1) or O(n), respectively, because a singly linked list must find the
previous tail. Storage is O(n). The class has no destructor.

### [copy_list_with_random_pointer.cpp](../02-data-structures/linked-lists/copy_list_with_random_pointer.cpp)

The goal is a deep copy of a list whose nodes have both `next` and `random`
links. The first pass creates one fresh node for every node on the original
`next` chain, builds the copied `next` chain in order, and records
`original pointer -> copied pointer` in an `unordered_map`. A second pass
visits corresponding old and new nodes and translates each old `random`
target through that map. The map is necessary because a random target can
point forward, backward, or to the same node; all copies must exist before
those references can be wired.

**Invariant and limits.** After pass one, each original list node has exactly
one mapped copy. During pass two, looking up a random target retrieves the
copy of that same target, preserving the graph's pointer relationships without
sharing nodes with the input. Expected time is O(n), and the map plus copied
nodes use O(n) additional storage. It assumes every non-null `random` pointer
points to a node in the `next`-reachable list. A null random target uses
`m[nullptr]`, which default-inserts a null mapped value. The function returns
null for an empty list. Neither original nor copied nodes are freed in this
demo.

### [doubly_linked_list.cpp](../02-data-structures/linked-lists/doubly_linked_list.cpp)

Each node has both `next` and `prev`, so the list can update either endpoint
without searching for a predecessor. `push_front` sets the new node's `next`
to the old head and fixes the old head's `prev`; `push_back` symmetrically
links through the tail. `pop_front` advances `head`, clears the new head's
`prev`, and deletes the old head. `pop_back` retreats `tail`, clears the new
tail's `next`, and deletes the old tail. Endpoint operations are intended to
be O(1); `print` follows `next` links in O(n). The list stores O(n) nodes.

**Edge-case bug.** When a one-node list is popped, the new endpoint becomes
null, but the code does not also clear the opposite endpoint. `pop_front`
leaves `tail` dangling; `pop_back` leaves `head` dangling. Both methods need
to set `head = tail = nullptr` for the one-node case. Empty pops are guarded,
but the class has no destructor and leaks any nodes left at exit.

### [flatten_a_multilevel_doubly_linked_list.cpp](../02-data-structures/linked-lists/flatten_a_multilevel_doubly_linked_list.cpp)

`flatten` performs a depth-first flattening of a doubly linked list with
`child` pointers. It walks the current level. When a node has a child, it
saves the node's former `next`, recursively flattens the child list, splices
that child head immediately after the current node, fixes the child's `prev`,
and clears the `child` pointer. It then finds the tail of the flattened child
chain and reconnects the saved `next` after that tail, repairing the back-link.
This yields depth-first order: a child chain is placed before the original
next node.

**Invariant.** After handling a child, the links form one ordinary doubly
linked chain for that portion; `prev` and `next` remain reciprocal and no
child link remains there. The code scans from each flattened child head to
find its tail. Nested child lists can therefore be rescanned repeatedly, so
the implementation can take O(n²) time in a deeply nested layout (rather
than the O(n) bound of a version that returns both head and tail). Recursion
uses O(d) stack space for maximum child nesting depth `d`; the relinking
itself is in place. It assumes well-formed doubly linked levels and that a
non-null child flattens to a non-null head. The sample prints only the `next`
chain and does not free allocated nodes.

### [has_cycle.cpp](../02-data-structures/linked-lists/has_cycle.cpp)

This uses Floyd's tortoise-and-hare cycle test. `slow` advances one link per
iteration and `fast` advances two. If the list ends, `fast` or `fast->next`
becomes null and there is no cycle. If a cycle exists, the fast pointer gains
one node per iteration on the slow pointer, so their distance around the
cycle eventually becomes zero and the pointers meet.

The result is based on pointer identity, not node values, so repeated values
do not create a false cycle. Time is O(n) and auxiliary space is O(1). Empty
and one-node acyclic lists are safe. The demo deliberately links the tail to
an earlier node; that cyclic allocation is not freed.

### [linked_list_cycle_ii.cpp](../02-data-structures/linked-lists/linked_list_cycle_ii.cpp)

This extends Floyd's cycle detection to return the cycle-entry node. First,
slow and fast advance one and two links until they meet inside a cycle; if the
list ends first, the function returns null. At a meeting, it resets `slow` to
the head and then advances both pointers one step at a time. Their next
meeting is the cycle entry.

**Why the reset works.** Let `a` be the distance from the head to the cycle
entry, and `b` the distance from entry to the first meeting point. The
fast/slow meeting condition implies that advancing one pointer from the head
by `a` steps and the other from the meeting by `a` steps places both at the
entry modulo the cycle length. This also handles a cycle that begins at the
head. The algorithm takes O(n) time and O(1) extra space and returns the node,
not merely its value. No nodes are allocated by the algorithm; the demo's
cycle must be broken before its nodes can be safely freed.

### [merge_two_sorted_lists.cpp](../02-data-structures/linked-lists/merge_two_sorted_lists.cpp)

The merge uses a stack-allocated dummy node and a `tail` pointer to build the
result by relinking existing nodes. While both input lists remain, it appends
the smaller current node and advances only that input pointer. On equal
values, `<=` selects from `list1`, making the merge stable with respect to the
two input sequences. Once one list is exhausted, the untouched remainder of
the other list is attached in one operation. Returning `dummy.next` skips the
sentinel.

The invariant is that the output prefix is sorted and contains exactly the
smallest nodes processed so far; the next selected head is the smallest
remaining value. Runtime is O(n + m), and auxiliary algorithm space is O(1)
because nodes are reused. The input lists must be sorted and should not share
nodes; shared tails can cause a node to be linked twice or create a cycle.
The demo's `collectList` helper allocates O(n + m) output storage, but that
storage is separate from the merge.

### [middle_of_linked_list.cpp](../02-data-structures/linked-lists/middle_of_linked_list.cpp)

Two pointers start at the head. On each iteration, slow advances one node
and fast advances two. When fast reaches the end (or the node before the
end), slow is at the middle. With an even number of nodes, this loop returns
the second of the two middle nodes, because fast is allowed to advance while
`fast->next` exists.

The speed ratio maintains the invariant that slow covers half the distance
fast has travelled. It takes O(n) time and O(1) space. A null head returns
null because the loop never runs. The demo then traverses and prints the
suffix starting at the returned middle, not only the middle node itself.

### [reverse_linked_list.cpp](../02-data-structures/linked-lists/reverse_linked_list.cpp)

The iterative reversal tracks `prev`, `curr`, and `nextNode`. Before changing
`curr->next`, it saves the old next link; it then points `curr` backward to
`prev`, advances `prev` to `curr`, and advances `curr` using the saved link.
When the traversal ends, `prev` is the new head.

At each iteration, the prefix ending at `prev` is already reversed, while
`curr` still begins the untouched suffix. Saving `nextNode` first prevents
losing the only path to that suffix. Every node is processed once: O(n) time
and O(1) extra space. The input list is mutated; an empty list returns null.
Any external tail pointer held by a caller would need updating.

### [reverse_nodes_in_k_group.cpp](../02-data-structures/linked-lists/reverse_nodes_in_k_group.cpp)

The recursive algorithm first advances a probe `k` nodes. If it reaches null
before completing the group, it returns the current head unchanged, preserving
the final short group. Otherwise, it recursively processes the suffix after
the current group, then reverses exactly `k` nodes by directing each node's
`next` pointer to the already-processed suffix. The returned pointer becomes
the head of this reversed group.

The key invariant is that recursion returns the correctly transformed suffix,
so `prevnode` is the link target for the last node of the current group.
Each node is probed and rewired a constant number of times, giving O(n) time
and O(n/k) recursive stack space for positive `k`. `k` must be greater than
zero: for `k <= 0`, the recursive call repeats with the same head and does not
make progress. The list is changed in place; a final group shorter than `k`
stays in original order.

### [swap_nodes_in_pairs.cpp](../02-data-structures/linked-lists/swap_nodes_in_pairs.cpp)

The algorithm processes two nodes at a time using `first`, `sec`, and
`third` (the node after the pair). It makes `sec` point to `first`, then
`first` point to `third`. For later pairs, `prev` links the previous pair's
tail to the new pair head; for the first pair, `head` is updated directly.
It then advances to the next pair. A final unpaired node is left untouched.

The invariant is that all pairs before `first` are correctly swapped and
connected, while the suffix beginning at `first` is not yet processed. It
takes O(n) time and O(1) extra space, mutating only links. Null and
single-node lists return unchanged. The loop's pair pointer updates are
specialized to this two-node-at-a-time traversal.

## Stacks and queues

### [celebrity_problem.cpp](../02-data-structures/stacks-and-queues/celebrity_problem.cpp)

A celebrity is known by everyone else and knows nobody else. The stack begins
with all people as candidates. It repeatedly removes two candidates `i` and
`j`: if `i` does not know `j`, `j` cannot be a celebrity, so `i` survives;
otherwise `i` knows someone and is eliminated, so `j` survives. Each
comparison safely eliminates one candidate. The remaining candidate is then
verified against every other row and column of the matrix; elimination alone
does not prove the candidate satisfies the definition.

The elimination invariant is that the true celebrity, if one exists, is
never discarded. The total is O(n) comparisons and O(n) stack space. The
matrix must be square and encode `arr[a][b] == 1` when `a` knows `b`. For
`n == 0`, `s.top()` is invalid; the caller must handle an empty population.

### [circular_queue.cpp](../02-data-structures/stacks-and-queues/circular_queue.cpp)

The queue stores values in a fixed array and wraps indices with modulo
capacity. `r` is the last written slot, `f` is the next slot to remove, and
`currsize` disambiguates full from empty. `push` checks fullness, advances
`r = (r + 1) % cap`, writes the value, and increments size. `pop` checks
emptiness, advances `f` similarly, and decrements size. `front` reads
`arr[f]`; `print` walks `currsize` logical elements starting at `f`, wrapping
as needed.

The invariant is `0 <= currsize <= cap`; the logical queue occupies exactly
the `currsize` slots beginning at `f`, with wraparound. Push, pop, front, and
empty are O(1); storage is O(cap). Capacity must be positive because modulo
zero is undefined. Empty `front()` returns `-1`, which is ambiguous if `-1`
is a valid queued value; callers should check `empty()` first. The destructor
releases the allocated array.

### [largest_rectangle_in_histogram.cpp](../02-data-structures/stacks-and-queues/largest_rectangle_in_histogram.cpp)

For each bar `i`, the algorithm finds the nearest strictly smaller bar to its
left and right. It scans right-to-left to fill `right`, then left-to-right to
fill `left`. Each scan uses a monotonic stack of indices, popping heights
greater than or equal to the current height; the first remaining index is
the nearest smaller boundary. If no boundary exists, it uses `n` or `-1`.
Bar `i` can then be the minimum height across width
`right[i] - left[i] - 1`, giving area `heights[i] * width`; the maximum area
over all bars is returned.

Every maximal rectangle has some minimum-height bar, and the nearest smaller
bars delimit the widest interval where that bar can span, so considering
each `i` covers an optimum. Each index is pushed and popped at most once per
scan: O(n) time and O(n) space for boundary arrays and stack. Equal heights
are popped so duplicates do not block wider spans. Heights are expected to
be nonnegative; an empty vector returns zero. The area uses `int`, so very
large values can overflow.

### [min_stack.cpp](../02-data-structures/stacks-and-queues/min_stack.cpp)

This stack encodes a new minimum in the same stack instead of keeping a
separate minimum stack. On the first push, the value becomes `minval`. When
a smaller `val` arrives, it stores the marker `2 * val - oldMin` and sets
`minval = val`; ordinary values are stored directly. A marker is always less
than the new minimum, which distinguishes it from a real top value.

For `top`, if the stored top is less than `minval`, the actual top is
`minval`. For `pop`, that marker allows recovery of the previous minimum:
`oldMin = 2 * minval - marker`. Otherwise, popping is an ordinary stack pop.
This preserves O(1) push, pop, top, and getMin with O(n) stack storage; the
stack uses `long long` so marker arithmetic for `int` inputs does not overflow
32-bit integers. `pop`, `top`, and `getMin` have no empty-stack guards and
must only be called when nonempty.

### [next_greater_element.cpp](../02-data-structures/stacks-and-queues/next_greater_element.cpp)

The scan runs from right to left. A stack holds values that may be the next
greater element for an earlier position. Before answering for `arr[i]`, it
pops values less than or equal to `arr[i]`: those values cannot be the answer
for this index or any earlier value that is at least as large. The remaining
top, if any, is the nearest value to the right that is strictly greater;
otherwise the answer is `-1`. The current value is then pushed as a candidate.

The stack invariant is that candidate values decrease from bottom to top and
all popped values are dominated by a closer, larger-or-equal value. Each item
is pushed and popped at most once, so time and result/stack storage are O(n).
The implementation prints a hard-coded nonempty vector; its loop initializes
an `int` from `arr.size() - 1`, so a generalized empty-vector case should be
handled explicitly to avoid unsigned-underflow conversion concerns.

### [next_greater_element_i.cpp](../02-data-structures/stacks-and-queues/next_greater_element_i.cpp)

This computes next-greater values for a reference array `nums2`, then answers
queries in `nums1`. Scanning `nums2` from right to left, it pops stack values
that are not strictly greater than the current value. The remaining stack top
is the next greater value, or `-1`; this mapping is stored by value in an
`unordered_map`. A second pass translates each `nums1` value through that map.

The monotonic stack computes all answers in O(m); mapping `n` queries takes
expected O(n), for expected O(n + m) time and O(m) auxiliary storage. The
standard problem assumptions are that values in `nums2` are distinct and
every query occurs there. Because the map is keyed by value, duplicates
cannot be distinguished by position. Querying an absent key via `m[key]`
silently inserts a default value of zero, so subset membership is a required
precondition for this implementation.

### [next_greater_element_ii.cpp](../02-data-structures/stacks-and-queues/next_greater_element_ii.cpp)

To model a circular array without building a doubled array, the algorithm
iterates virtual indices from `2n - 1` down to zero and uses `i % n` to read
the current value. The stack stores indices of candidate greater values.
Values less than or equal to the current value are popped, leaving the nearest
strictly greater candidate across the circular boundary, if one exists. The
answer is written at `i % n`; the second traversal supplies wraparound
candidates, while the first traversal's results are the final answers.

The monotonic stack ensures each virtual position is processed in constant
amortized work, giving O(n) time and O(n) result/stack space. Equal values are
not greater and are popped. Empty input returns an empty result because the
loop is skipped before modulo is evaluated.

### [previous_smaller_element.cpp](../02-data-structures/stacks-and-queues/previous_smaller_element.cpp)

The left-to-right scan maintains a stack of values that may be the nearest
smaller value to the left. Before querying for `arr[i]`, it pops values
greater than or equal to the current value; none can be the answer because
the current value is closer and no larger. The remaining top is therefore the
nearest strictly smaller value, or `-1` if the stack is empty. The current
value is pushed for later positions.

Each value is pushed once and popped at most once, so time is O(n) and
stack/result storage is O(n). The stack is monotonic increasing from bottom
to top. The sentinel `-1` can be confused with a legitimate smaller value of
`-1`; a generic API should use a separate presence indicator or a sentinel
outside the input domain.

### [queue.cpp](../02-data-structures/stacks-and-queues/queue.cpp)

This linked-list queue keeps pointers to the first (`head`) and last (`tail`)
nodes. `push` adds at the tail, while `front` reads the head and `pop`
removes and deletes the head. When the final node is removed, `tail` is reset
to null as well; otherwise a future push could link through a dangling tail.
This maintains FIFO order without shifting elements.

Push, pop, front, and empty are O(1), and n queued values occupy O(n) nodes.
Empty pop/front operations are guarded, with front returning `-1`; that value
is ambiguous if it is valid data. The class has no destructor for nodes left
in the queue at destruction; the demo drains it completely.

### [stack.cpp](../02-data-structures/stacks-and-queues/stack.cpp)

This is a usage demonstration of `std::stack<int>`, not a custom stack
implementation. It pushes 10, 20, and 30, then repeatedly prints `top()` and
pops until empty. Since a stack is last-in, first-out (LIFO), output appears
in reverse insertion order: 30, 20, 10. Standard stack push/top/pop/empty
operations are O(1) for the underlying default container; storing n values
uses O(n) space. The loop checks `empty()` before calling `top()` or `pop()`,
which avoids invalid empty-stack operations.

### [stack_ll.cpp](../02-data-structures/stacks-and-queues/stack_ll.cpp)

This custom wrapper implements a LIFO stack using `std::list<int>`. It uses
the list's front as the stack top: `push` calls `push_front`, `top` reads
`front`, and `pop` calls `pop_front`. All three operations are O(1); n values
use O(n) storage plus per-node allocation overhead. The demo prints from top
to bottom, so values appear in reverse push order.

`top` and `pop` do not check whether the list is empty; callers must test
`empty()` first. The sample does so in its loop. This is a structure
demonstration; the C++ standard library already provides `std::stack`.

### [stack_vector.cpp](../02-data-structures/stacks-and-queues/stack_vector.cpp)

This LIFO wrapper uses the end of a `vector<int>` as the stack top. `push`
appends with `push_back`, `top` indexes the final element, and `pop` removes
it with `pop_back`. Appending is amortized O(1) (an occasional capacity
growth moves elements); top, pop, and empty are O(1). The vector stores O(n)
values and may reserve extra capacity.

The representation keeps the most recently pushed value at index
`v.size() - 1`, which is why the vector back is the correct top. `top` and
`pop` have no empty guard and must only be called on a nonempty stack. The
sample loop checks `empty()` first.

### [stock_span.cpp](../02-data-structures/stacks-and-queues/stock_span.cpp)

For each day `i`, stock span is the number of consecutive days ending at `i`
whose prices are no greater than today's price. The stack stores indices of
previous prices in strictly decreasing order. Before computing a span, it
pops all indices whose prices are less than or equal to the current price;
they are blocked by today's price and cannot be the nearest previous greater
price. If no index remains, the span is `i + 1`; otherwise it is `i - top`,
the distance to the nearest previous strictly greater price.

Each day enters and leaves the stack at most once, so time is O(n), with
O(n) stack and result space. The index, rather than price, is stored so the
span distance can be computed. Prices are compared using `<=`, so equal
prices are included in the span.

### [valid_parentheses.cpp](../02-data-structures/stacks-and-queues/valid_parentheses.cpp)

The scan pushes every opening bracket. For a closing bracket, it first rejects
an empty stack, then checks that the top opener is the matching type; a match
is popped, and a mismatch returns false immediately. At the end, the string is
valid only if the stack is empty, meaning every opener found its closer.

The stack invariant is that it contains precisely the unmatched opening
brackets from the processed prefix, in nesting order. This enforces both
matching types and proper nesting (so `([)]` fails). Runtime is O(n) and
space is O(n). The implementation treats every character that is not one of
`(`, `{`, `[` as if it were a closing bracket; thus it is intended for strings
containing only the six bracket characters.

## Strings

### [character_array.cpp](../02-data-structures/strings/character_array.cpp)

This demonstrates C-style character buffers and delimiter-based input rather
than a separate string algorithm. `cin.getline(str4, 100, '$')` reads at most
99 characters into the fixed buffer, appends the terminating null character,
and stops before the first `$` (or at the length limit/end of input). Printing
`str4` relies on that null terminator. The other examples in the file are
commented out and illustrate null-terminated arrays, `strlen`, indexing, and
whitespace-delimited versus line input.

The active read and output take O(k) time for k characters and use a fixed
100-byte buffer, O(1) space with respect to input length. Input longer than
the buffer is truncated and sets stream state; the delimiter is not stored.
The program does not check whether input succeeded before printing.

### [loops.cpp](../02-data-structures/strings/loops.cpp)

The first loop visits characters by index; the range-based loop visits the
same characters directly. Both print each character, so each pass takes
O(n) time. `std::reverse(str.begin(), str.end())` then swaps characters from
both ends toward the middle to reverse the string in place, also O(n) time
and O(1) auxiliary space. The string storage is O(n). The demo shows traversal
and reversal rather than implementing a separate search or parsing algorithm.

### [palindrome.cpp](../02-data-structures/strings/palindrome.cpp)

Two indices begin at the first and last characters. The loop compares
symmetrical positions, moving both inward until they meet or cross. Any
mismatch sets `ispalindrome` to false; it continues scanning instead of
returning early, then prints according to the final flag. If all mirrored
pairs match, the string reads the same in both directions.

The comparison takes O(n) time and O(1) extra space. This is an exact,
case-sensitive character comparison: spaces and punctuation are significant.
The hard-coded example is nonempty. A reusable version should handle an empty
string explicitly, since `str.length() - 1` is an unsigned subtraction before
conversion to `int`.

### [permutation_in_string.cpp](../02-data-structures/strings/permutation_in_string.cpp)

The target string `s1` is counted into a 26-entry lowercase-letter frequency
array. For every starting index in `s2`, the implementation builds a fresh
frequency array for up to `|s1|` consecutive characters and compares all 26
counts. Equal frequencies prove the window is a permutation of `s1`, so it
returns true; otherwise it tries the next start.

The fixed window length is what makes frequency equality sufficient: order
does not matter, but every letter count must match. This implementation
rebuilds each window rather than sliding counts forward, so its time is
O((n - m + 1) * (m + 26)) when `n >= m`, not O(n + m) as a sliding-window
implementation could achieve. Extra frequency storage is O(26). It assumes
lowercase English letters because it indexes `ch - 'a'`. An empty `s1` with
nonempty `s2` returns true, but both strings empty returns false because the
outer loop never executes.

### [remove_all_occurrences.cpp](../02-data-structures/strings/remove_all_occurrences.cpp)

The loop searches for the first occurrence of `part`; if one exists, `erase`
removes that range and the search starts again on the shortened string. The
process continues until no occurrence remains. Restarting is important:
removing a substring can bring characters together and create a new match
that did not exist in the original string.

The final string contains no occurrence of `part` because the loop exits only
when `find` returns `npos` (which compares greater than the string length).
Repeated searching and shifting suffixes during erase can take O(n²) time in
the worst case for a fixed pattern; the mutable copy of `s` uses O(n) storage.
`part` must be nonempty: searching for an empty string returns position zero
and erasing zero characters never makes progress, causing an infinite loop.

### [reverse_words.cpp](../02-data-structures/strings/reverse_words.cpp)

The method reverses the entire string first, which puts words in reverse
order but also reverses each word's characters. It then scans through the
reversed string, collects characters until a space, reverses that temporary
word, and appends nonempty words to the result. Skipping empty collected
words removes repeated and leading/trailing spaces; the result is assembled
with a leading space and `substr(1)` removes that extra separator.

The two scans and character copies take O(n) time; the result and temporary
word use O(n) additional storage. The order of words is reversed while
characters inside each word retain their original order. Empty or all-space
input leaves `ans` empty, so `ans.substr(1)` throws; a general implementation
should return an empty string before removing the leading separator.

### [string.cpp](../02-data-structures/strings/string.cpp)

This is a `std::string` operations demonstration. It prints an initialized
string, replaces it with a full line from `getline`, concatenates two strings,
compares them for equality, and prints one string's length. Concatenation
creates a new string whose contents are the two operands in sequence;
equality compares contents, not object identity. Reading, copying, concatenating,
and printing are O(n) in the number of characters involved; stored strings use
O(n) space. There is no custom algorithm or input validation beyond the
standard library's `getline` behavior.

### [string_compression.cpp](../02-data-structures/strings/string_compression.cpp)

The read index `i` scans maximal runs of equal characters. For each run, the
algorithm writes the character at the next output index `idx`. A run of length
one writes only the character; a longer run writes the decimal digits of its
count after it. Since the output prefix never grows beyond the portion of the
input already consumed, writes do not overwrite unread characters. The vector
is resized to `idx` after the scan, and the method returns that compressed
length.

The invariant is that `chars[0..idx)` contains the encoding of all completed
runs and `i` points at the next unread run. Each character is read once and
written at most once plus its count digits, giving O(n) time. The algorithm
compresses in place; the temporary `to_string` uses O(log n) transient space
for a run count, otherwise auxiliary space is O(1). Empty input returns zero.
The caller should use only the returned prefix/length (the method also
resizes the vector to it).

### [valid_palindrome.cpp](../02-data-structures/strings/valid_palindrome.cpp)

This is a two-pointer palindrome check that ignores non-alphanumeric
characters and letter case. `start` and `end` move inward. If the left
character is not alphanumeric, only `start` advances; if the right is not,
only `end` retreats. When both are valid, their lowercase forms are compared.
A mismatch returns false immediately; crossing pointers means every relevant
pair matched.

At every step, skipped punctuation is irrelevant and the remaining interval
contains all unchecked characters, so the procedure tests exactly the
normalized sequence. Runtime is O(n); the input is passed by value, so this
function also has an O(n) string copy, while the two-pointer state itself is
O(1). It is designed for byte-oriented English text, not Unicode
normalization. `tolower` should receive an `unsigned char` for arbitrary
non-ASCII bytes, and the file should explicitly include `<cctype>`. The
empty-string boundary is not handled explicitly before `s.length() - 1`;
portable code should return true for empty input before that subtraction.
