# Fundamentals: source-by-source explanations

## Binary and bitwise

### [basic_operators.cpp](../01-fundamentals/binary-and-bitwise/basic_operators.cpp)

This is an operator demonstration rather than an algorithm. With `a = 6` (`0110` in binary) and `b = 10` (`1010`), it prints their bitwise OR (`1110`), AND (`0010`), and XOR (`1100`). It then shifts `a` left and right by one bit; for these positive values, the results are 12 and 3. Each expression is evaluated independently, so no state is carried between operations.

The outputs illustrate that bitwise operators work on corresponding bits, unlike logical operators, which treat operands as truth values. The work and storage are constant, O(1). The displayed values are fixed-width signed `int`s; shift behavior and signed representations can matter for negative values, and left-shifting into an unrepresentable signed result is not safe to generalize from this positive example.

### [binary_to_decimal.cpp](../01-fundamentals/binary-and-bitwise/binary_to_decimal.cpp)

`bintodec` reads a binary numeral written as decimal digits (for example, the input `1011`, not an integer whose value is already eleven). It repeatedly takes the rightmost decimal digit with `% 10`, removes that digit with `/ 10`, and adds `digit * pow` to the answer. `pow` starts at 1 and doubles each iteration, tracking the binary place values 1, 2, 4, 8, and so on. Thus `1011` contributes `1*1 + 1*2 + 0*4 + 1*8 = 11`.

The invariant is that `ans` holds the value of the binary digits already removed, at their correct place values. For `d` input digits the loop is O(d) time and O(1) extra space. The code assumes a nonnegative input containing only 0 and 1; it does not validate digits, so other digits are still accumulated as if they were bits. Zero produces zero, a negative input skips the loop and also produces zero, and sufficiently long inputs can overflow `int`.

### [decimal_to_binary.cpp](../01-fundamentals/binary-and-bitwise/decimal_to_binary.cpp)

`dectobin` converts a nonnegative decimal integer into a *decimal integer containing binary digits*. Repeated division by two yields the next least-significant binary bit as `decno % 2`; the quotient becomes the next value to process. `pow` grows as 1, 10, 100, … so each bit is placed in the corresponding decimal digit position of `ans`. For example, decimal 13 yields remainders 1, 0, 1, 1 and constructs the displayed numeral 1101.

After each iteration, `ans` represents the bits extracted so far in reverse-extraction order, with the current bit in its final decimal digit position. The number of iterations is O(log₂ n) for positive `n`, with O(1) auxiliary space. Zero naturally prints zero; negative values skip the loop and also print zero. This representation is not a binary string, and the decimal accumulation can overflow even when the binary result itself would fit in a machine integer.

### [power_of_two.cpp](../01-fundamentals/binary-and-bitwise/power_of_two.cpp)

After reading `n`, the program checks `n > 0 && (n & (n - 1)) == 0`. A positive power of two has exactly one set bit; subtracting one clears that bit and sets all lower bits, so the bitwise AND is zero. For example, `8` is `1000`, while `7` is `0111`; their AND is zero. The positivity check excludes zero, which would otherwise also satisfy the bit test.

The test takes O(1) time and O(1) space. It assumes ordinary representable `int` input; because the test is short-circuited for nonpositive values, `n - 1` is evaluated only when `n > 0`. No input validation beyond this predicate is needed.

## Functions

### [factorial_and_ncr.cpp](../01-fundamentals/functions/factorial_and_ncr.cpp)

`factorial(n)` multiplies the integers from 1 through `n`, starting from the multiplicative identity 1. `nCr(n, r)` then applies the combination formula `n! / (r! (n-r)!)`. The fixed example computes `6 choose 3`, which is 20. The factorial helper is reused for all three terms.

For the intended domain `n >= 0` and `0 <= r <= n`, the calculation takes O(n) time overall and O(1) extra space. The loop gives `0! = 1`. Invalid arguments are not checked: negative factorial inputs also return 1, and out-of-range `r` can lead to meaningless arithmetic or division by zero. `int` factorials overflow quickly, and the intermediate products may overflow before the final quotient is formed.

### [fibonacci.cpp](../01-fundamentals/functions/fibonacci.cpp)

The function reads a count `n`, initializes the consecutive Fibonacci values to `a = 0` and `b = 1`, then repeats `n` times: print `a`, compute `next = a + b`, and advance the pair to `(b, next)`. This prints the first `n` terms starting with zero, without storing the sequence. Keeping the last two values is sufficient because every new term is their sum.

For positive `n`, the running time is O(n) and auxiliary space is O(1). If `n <= 0`, the loop prints nothing. The values use `int`, so sufficiently long sequences overflow; the implementation does not detect that.

### [is_prime.cpp](../01-fundamentals/functions/is_prime.cpp)

`prime(n)` tries every integer divisor from 2 through `n-1`. If any divides `n` evenly, it clears the `isPrime` flag; after the loop it prints the corresponding message. The example calls it with 11. The underlying idea is that a composite number has a nontrivial divisor, but this implementation neither stops after finding one nor restricts the search to divisors up to the square root.

As written, the trial loop costs O(n) time and O(1) space for positive `n`, not O(√n). It incorrectly reports 1, 0, and negative integers as prime because no candidate divisor is tested for them. A correct use therefore requires `n >= 2`; the return value is always 0 and the result is communicated only through output.

### [prime_in_range.cpp](../01-fundamentals/functions/prime_in_range.cpp)

The function reads inclusive endpoints `start` and `end`. For each integer `i` in that interval, it resets a flag and tests divisors `j = 2` through `i-1`; any exact divisor marks `i` as not prime. It prints a status for every value, rather than only printing primes.

For an interval of `k` values ending at a positive `end`, this direct trial division can take O(k·end) time in the worst case and O(1) auxiliary space. It does not stop once a divisor is found and does not use the square-root bound. Values below 2 are incorrectly labeled prime (including zero, one, and negatives). If `start > end`, no values are printed. The intended input should be a range of integers at least 2.

### [sum_of_digits.cpp](../01-fundamentals/functions/sum_of_digits.cpp)

`sumofdigit` repeatedly extracts the final base-10 digit using `% 10`, removes it using integer division by 10, and adds it to an accumulator. The fixed input 2365 is processed as 5, 6, 3, 2, producing 16. Once the number is exhausted, the accumulator is returned.

For a nonnegative integer with `d` decimal digits, it takes O(d) time and O(1) extra space. Zero returns zero because the loop is skipped. Negative numbers also return zero rather than the sum of their digits, since the loop condition is `num > 0`; the intended domain is nonnegative input.

## Math

### [armstrong_number.cpp](../01-fundamentals/math/armstrong_number.cpp)

`isarmstrong` saves the original number, then repeatedly extracts each decimal digit and adds its cube to `sumofcubes`. It compares that total with the original input. For the sample 153, the sum is `1³ + 5³ + 3³ = 153`, so it prints that the number is Armstrong.

For a nonnegative input with `d` digits, the digit scan is O(d) time and O(1) space. The implementation specifically cubes every digit; it is not the general definition that raises each digit to the number of digits. Zero returns true because both the initial sum and original value are zero. Negative inputs are not handled as intended, and large sums can overflow `int`.

### [gcd.cpp](../01-fundamentals/math/gcd.cpp)

This file demonstrates Euclid's algorithm in two forms and derives the least common multiple. The iterative `gcd` repeatedly replaces the larger positive operand by its remainder modulo the smaller; when one reaches zero, the other is the GCD. `gcdrec` expresses the same reduction recursively as `gcdrec(b, a % b)`, with `b == 0` as its base case. The sample evaluates both for 20 and 28, obtaining 4. `lcm` uses `a*b / gcdrec(a,b)`, producing 140.

For positive inputs, the Euclidean reductions take O(log min(a,b)) time. The iterative version uses O(1) extra space; the recursive version uses O(log min(a,b)) call-stack space. These implementations assume nonnegative/positive values and do not normalize signs; the iterative loop in particular does not correctly handle negative inputs. `lcm` can overflow in `a*b` and divides by zero when both arguments are zero.

### [prime_check.cpp](../01-fundamentals/math/prime_check.cpp)

The program sets `n` to 21, assumes it is prime, and tests every divisor from 2 to `n-1`. Finding any divisor clears the flag; after the loop it prints the result. Since 3 divides 21, the output says it is not prime. This is a fixed-input version of trial division, not an optimized prime test.

The loop uses O(n) time and O(1) space as written; it does not stop at the first divisor or at √n. For `n < 2`, the loop has no iterations and the program incorrectly reports prime. The sample's chosen positive composite number avoids that particular edge case.

### [reverse_number.cpp](../01-fundamentals/math/reverse_number.cpp)

`reverse` starts with the fixed value 125. Each iteration takes the last digit with `% 10`, appends it to `revnum` by multiplying the partial result by 10 and adding the digit, then removes the last digit from `num`. The digit order is therefore reversed, and `main` prints 521.

For a nonnegative number with `d` digits, this is O(d) time and O(1) space. Zero and negative inputs would skip the loop and return zero. The overflow guard shown checks the current `num`, rather than the value being extended (`revnum`), and does not check the final digit boundary; it is therefore not a general overflow-safe reversal. The present fixed input is small enough not to overflow. The code also uses `INT_MAX`/`INT_MIN` without directly including the standard header that guarantees those macros, so portability may depend on the compiler's transitive includes.

## Object-oriented programming

### [abstraction.cpp](../01-fundamentals/oop/abstraction.cpp)

`shape` is an abstract base class because it declares the pure virtual operation `draw`. A `shape` itself cannot be instantiated; a concrete derived type must provide an override. `circle` implements `draw` by printing a circle-specific message, and `main` constructs a `circle` and calls that implementation.

The example demonstrates abstraction as a required interface: callers can rely on a shape supporting drawing without the base class specifying how each shape draws. This sample calls through the concrete object rather than a base pointer/reference, so it demonstrates the contract and implementation but does not show runtime dispatch. The operation has constant-time output apart from stream I/O; no algorithmic state or edge case is involved.

### [basics.cpp](../01-fundamentals/oop/basics.cpp)

`Teacher` groups public data (`name`, `department`, and `subject`) with a private `salary`. `setsalary` and `getsalary` provide controlled access to the private field, while `change_department` updates the public department through a member function. `main` fills in a sample teacher, sets the salary to 25000, changes the department, and prints selected fields.

This demonstrates class encapsulation and the distinction between public and private members, not an algorithm. The setters/getters perform constant-time assignments or reads. There is no constructor initializing `salary`, so reading it before calling `setsalary` would read an indeterminate value; the sample avoids that by setting it first.

### [constructor.cpp](../01-fundamentals/oop/constructor.cpp)

`Teacher` demonstrates a default constructor, a parameterized constructor, and a user-defined copy constructor. The sample constructs `t1` with values, copies it to `t2`, changes `t2.subject`, and prints both objects to show that ordinary string and numeric members are copied independently.

`Student` owns a dynamically allocated `double`. Its constructor allocates and stores the CGPA; its custom copy constructor allocates a different `double` and copies the pointed-to value. This is a deep copy: changing `s2`'s CGPA to 9.2 does not change `s1`'s 9.8. The operations are constant-time apart from string copying and allocation. `Student` has no destructor, so its allocations leak; its compiler-generated copy assignment would also copy the raw pointer shallowly. The copy constructors take non-const lvalue references, limiting what they can copy. The example demonstrates construction/copy semantics rather than an algorithm.

### [destructor.cpp](../01-fundamentals/oop/destructor.cpp)

`Student` allocates one `double` in its constructor, stores the address in `cgpaptr`, and provides `getinfo` to display the value. Its destructor calls `delete` on that owned allocation and prints a message. The local object in `main` is destroyed automatically when `main`'s scope ends, illustrating deterministic cleanup tied to object lifetime.

Construction, reading, and release are O(1) aside from stream I/O. The sample creates only one object and does not copy it. Because the class leaves the default copy operations in place, copying a `Student` would copy the pointer rather than the allocation and could cause double deletion; safe general-purpose ownership would require appropriate copy/move behavior or a standard smart pointer.

### [friend_class.cpp](../01-fundamentals/oop/friend_class.cpp)

`Box` stores `width` privately and initializes it through its constructor. The declaration `friend class BoxInspector` grants every member of `BoxInspector` access to `Box`'s private members. The inspector's `getWidth` reads that field, and `main` prints the width of a box initialized to 10.

This demonstrates class-level friendship as an explicit exception to encapsulation; it is not inheritance and does not make the private field public to unrelated code. The getter is constant-time. Friendship is granted by the class being inspected (`Box`), and applies to the inspector class's member functions.

### [friend_function.cpp](../01-fundamentals/oop/friend_function.cpp)

`Box` keeps its width private but declares the non-member function `getWidth(const Box&)` as a friend. The function is defined outside the class like an ordinary free function, then reads `box.width` because of that declaration. `main` constructs a width-10 box and calls the function with it.

This contrasts with a member getter: friendship gives this specifically named function permission to access private state, but does not make it a `Box` member or grant access to other functions. The read is O(1), and the const reference avoids copying the object.

### [inheritance.cpp](../01-fundamentals/oop/inheritance.cpp)

`Person` supplies a name and age. `Student` derives from it (single inheritance), adds a roll number, and initializes the base through its constructor initializer list. `gradstudent` derives from `Student`, demonstrating multilevel inheritance; it inherits `getinfo`, so the sample prints the inherited name, age, and roll number. The separate `Father` and `Mother` bases are combined by both `Daughter` and `Son`, demonstrating multiple inheritance and a hierarchical use of those base classes.

This is a relationship/type-reuse demonstration, not an algorithm. Constructing and printing each sample object takes constant work apart from string handling and output. `gradstudent` does not initialize its `research` field, so it remains an empty string in this example. The member is spelled `mohter_name` in the source; the example assigns that exact member. There is no virtual behavior or diamond-shaped shared base in these declarations.

### [polymorphism.cpp](../01-fundamentals/oop/polymorphism.cpp)

`Student` overloads its constructors: no argument prints a default-construction message, while a string argument stores a name and prints a parameterized-construction message. `print::show` is overloaded for `int` and `char`, so the compiler selects a matching function for 10 and `'H'`. These are examples of compile-time polymorphism.

`Child` also defines methods with the same names as methods in `Parent`. `getinfo` hides the parent's nonvirtual method; `hello` overrides the parent's virtual method. The sample calls each object directly, so it shows the two implementations but does not demonstrate dynamic dispatch through a `Parent*` or `Parent&`. The examples have no evolving algorithmic state; method execution is constant work apart from output.

### [static.cpp](../01-fundamentals/oop/static.cpp)

The function `fun` contrasts a static local `x` with an ordinary local `y`. `x` is initialized once and retains its value between calls, while `y` is recreated as zero on each call. The three calls therefore print `x` as 0, 1, and 2, but print `y` as zero every time; increments occur after each print.

The `abc` examples contrast an automatic object, destroyed at the end of its enclosing block, with a block-local static object whose lifetime lasts until program termination. `A::inca` demonstrates a member function changing an object's field; `main` initializes that field to zero before using it. These are lifetime and state demonstrations, not algorithms, and the operations are O(1). The static object's destructor runs during program shutdown, after the subsequent statements in `main`.

## Patterns

### [butterfly_pattern.cpp](../01-fundamentals/patterns/butterfly_pattern.cpp)

With `n = 4`, the first group of rows grows two wings: for each `i` from 0 through `n`, it prints `i` stars, two gaps of `n-i` spaces, then `i` stars. The second group mirrors the growth in reverse: it prints `n-i` stars on each side and two gaps of `i` spaces. Each row is built from its left wing, center gap, and right wing.

The loop counters directly maintain the intended row widths: as stars grow by one on each side, the central gap shrinks by one on each side, and vice versa. The output costs O(n²) characters and time, with O(1) auxiliary space. The `i = n` top row and `i = 0` bottom row are both fully filled, so this exact code prints the middle row twice. For `n = 0`, it prints two empty rows.

### [hollow_diamond.cpp](../01-fundamentals/patterns/hollow_diamond.cpp)

The first loop prints the top half in `n` rows. Each row begins with `n-i-1` spaces, then a boundary star; except at the tip, it prints an interior gap of `2*i-1` spaces and the other boundary star. The second loop prints the lower half in `n-1` rows, increasing indentation and shrinking the interior gap until the final bottom tip contains one star.

The two boundary stars define each row's outline while the calculated leading and interior spaces center the shape and preserve its hollow interior. For positive `n`, there are `2*n-1` rows and O(n²) output/time; auxiliary space is O(1). `n = 1` yields just the top tip and `n = 0` yields no rows. The sample fixes `n` at 4.

### [pyramid_pattern.cpp](../01-fundamentals/patterns/pyramid_pattern.cpp)

For each row index `i` from 0 to `n-1`, the program first prints `n-i-1` leading spaces. It then prints an ascending sequence `1` through `i+1`, followed by a descending sequence `i` through `1`. Thus the numeric portion is symmetric around its peak: the first row is `1`, and the last row for `n=4` is `1234321`.

The row index controls both indentation and the number of digits, so each row is centered relative to the others. Printing all rows takes O(n²) time and output space on the stream, with O(1) auxiliary space. The code assumes a nonnegative `n`; it uses single-character digits and is intended for small row counts, since values above 9 would not produce multi-digit numbers in the usual visual sense.

## Pointers

### [array_pointers.cpp](../01-fundamentals/pointers/array_pointers.cpp)

The array `arr` contains five integers. When passed to `cout`, its name decays to a pointer to its first element, so the first line is an address. Dereferencing the array name with `*arr` reads element zero, which is 1. The actual address varies by execution and environment.

This is a pointer/array relationship demonstration, not a search or traversal algorithm. The two operations take O(1) time and use O(1) extra space beyond the fixed array. The dereference is valid because the array has at least one element.

### [basic.cpp](../01-fundamentals/pointers/basic.cpp)

`a` stores 10, `b` stores the address of `a`, and `c` stores the address of `b`. Printing `&a`, `b`, and `c` shows the three address relationships; printing `*b` and `**c` follows one and two levels of indirection respectively, yielding 10 both times.

The key relationship is that a pointer's type describes what one dereference produces: `b` is an `int*`, while `c` is an `int**`. Address values are runtime-dependent. All shown dereferences are valid because the pointer chain is initialized and its objects remain alive; each operation is O(1) time and space.

### [pass_by_reference.cpp](../01-fundamentals/pointers/pass_by_reference.cpp)

The three functions show different parameter semantics. `changea(int value)` receives a copy, so assigning 10 changes only the local parameter. `change(int* pointer)` receives an address and assigns through it, changing the caller's integer to 15. `changeA(int& reference)` aliases the caller's integer directly and changes it to 20. Accordingly, the original values printed before the calls are 5, 10, and 15; afterward they are 5, 15, and 20.

This demonstrates value passing versus indirect and reference-based mutation. Each function performs O(1) work and uses O(1) extra space. The pointer version requires a valid, non-null pointer; `main` passes the address of a live local variable, so that precondition is met.

### [pointer_arithmetic.cpp](../01-fundamentals/pointers/pointer_arithmetic.cpp)

The first part prints a pointer to the single integer `a`, increments and decrements it, then adds and subtracts offsets. Pointer arithmetic advances in units of the pointed-to type, not bytes. Because `a` is not an array, only its address and the one-past position are valid to form; later offsets shown are outside that object and are not valid pointer arithmetic. Their printed values are not portable.

The array part shows that `arr` points to its first element, `arr + 1` points to the next element, `*arr` is 1, and `*(arr+2)` is 3. The final comparisons use two uninitialized pointers (`ptr` and `ptr2`). Reading, printing, or comparing these indeterminate pointer values has undefined behavior, so neither their output nor the program's behavior is reliable. Valid pointer arithmetic/comparison is constant-time, but this file intentionally includes invalid examples; pointer calculations must stay within the same array object or one past its end, and that one-past pointer must not be dereferenced.

## Recursion

### [basic.cpp](../01-fundamentals/recursion/basic.cpp)

This file demonstrates three recursive functions. `printnums` prints `n` and calls itself with `n-1` until the base case `n == 1`, producing 10 down to 1 for the sample. `factorial` returns 1 at `n == 0`; otherwise it multiplies `n` by the result for `n-1`, so `factorial(4)` is 24. `sum` similarly adds `n` to the sum through `n-1`, with 1 as its base case, producing 10 for 4.

Each function's recursive call reduces the argument toward a base case, which is the termination invariant for the intended positive inputs. For `n >= 1`, each takes O(n) time and O(n) call-stack space. `factorial(0)` also works, but `printnums(0)` and `sum(0)` continue into negative values and eventually exhaust the stack; negative factorial inputs likewise do not reach zero. `int` results can overflow for larger values.

### [permutate_string.cpp](../01-fundamentals/recursion/permutate_string.cpp)

`permutatestring(str, idx)` fixes the character at position `idx` by trying every character from `idx` to the end. For each choice, it swaps that character into the current position, recursively permutes the remaining suffix, then swaps back to restore the string before trying the next choice. When `idx` reaches the string length, the current ordering is complete and is printed. The sample `"abc"` therefore produces all six positional permutations.

At each recursion level, every remaining character is considered once, so a string of length `n` produces `n!` leaves and O(n·n!) total printing/copying work for distinct characters. The string is passed by value, so active recursive frames can hold O(n²) characters in copies (plus O(n) stack depth), even though the swap/backtrack state within one string is constant. Repeated characters produce duplicate permutations; an empty string reaches the base case and prints one empty permutation.

### [print_all_subset.cpp](../01-fundamentals/recursion/print_all_subset.cpp)

At each index `i`, `printsubset` explores two branches: include `arr[i]` by pushing it into `ans`, recurse, then pop it to restore the current subset; and exclude it by recursing without that value. When `i` reaches the array length, the accumulated subset is printed. Each of the `n` input positions independently has two choices, so the sample has `2³ = 8` outputs, including the empty subset.

The push/pop pair is the backtracking invariant: after the include branch, the candidate subset is restored before exclusion is explored. Enumerating and printing all subsets costs O(n·2ⁿ) time, including their output; `ans` is passed by value, so recursive frames may collectively retain O(n²) element copies at peak depth. Duplicate input values can yield identical-looking subsets because choices are by position. An empty input prints one empty subset.

### [sorted_or_not.cpp](../01-fundamentals/recursion/sorted_or_not.cpp)

`issorted` checks the final adjacent pair, `arr[n-2]` and `arr[n-1]`, then recursively checks the prefix of length `n-1`. The base cases of lengths zero and one are sorted. The conjunction uses short-circuit evaluation: if the last pair is out of nondecreasing order, it returns false without checking the earlier prefix. The sample `[1,2,3,4,5]` returns true.

Conceptually, the correctness invariant is that the prefix is sorted exactly when every adjacent pair is nondecreasing; recursively checking one pair and the remaining prefix covers all pairs. There are O(n) comparisons and calls when the input is sorted, but `vector<int> arr` is passed by value, copying the vector at each call; the actual worst-case time is O(n²), with O(n²) peak storage across recursive copies and O(n) stack depth. The function assumes `n` is between zero and `arr.size()`; a larger or negative `n` can index out of bounds.
