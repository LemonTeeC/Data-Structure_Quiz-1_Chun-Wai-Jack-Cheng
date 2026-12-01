# Q1: Sorting Algorithms

## 1. Requirements

Implement bubble sort, insertion sort, selection sort, merge sort, heap sort, and quicksort for integer arrays. Every function sorts the supplied array in ascending order and preserves its length and multiset of elements. Empty arrays, single elements, duplicates, negative numbers, and the full `int` value range are supported.

| Function | Design |
|---|---|
| `BubbleSort(Array&)` | Swap adjacent inversions; stop early when no swap occurs |
| `InsertionSort(Array&)` | Insert each value into the sorted prefix |
| `SelectionSort(Array&)` | Select the minimum remaining value |
| `MergeSort(Array&)` | Recursively split and merge using one shared buffer |
| `HeapSort(Array&)` | Build an array max-heap, then move each maximum to the end |
| `QuickSort(Array&)` | Middle-position pivot, three-way partition, recurse on the smaller part |

`Array` is an alias for `std::vector<int>`. Functions modify the original array and return `void`.

## 2. Coding Standards

Use C++17 and compile with `-Wall -Wextra -Wpedantic`.

- Store integer arrays in `std::vector<int>` (contiguous, dynamically sized arrays).
- Implement the requested algorithms directly; use `std::sort` and `std::priority_queue` only as test oracles.
- Use `std::size_t` for sizes and indices; check boundaries before subtracting.
- Use RAII and `std::unique_ptr` for owning tree links. Parent pointers are non-owning.
- Pass arrays by reference, use `const` for read-only access, and avoid global mutable state.
- Throw `std::out_of_range` for invalid empty-heap operations.
- Reuse helpers instead of copying the same algorithm between exercises.

## 3. Coding Style

Use two-space indentation, braces for multi-line blocks, descriptive names, `PascalCase` for classes/functions, and `snake_case` for variables. Private/protected data members end in `_`. Keep code inside namespace `quiz1`, qualify standard-library names with `std::`, and include header guards. Header-defined free functions are `inline` so multiple translation units may include them. Comments explain invariants, ownership, and non-obvious decisions.

These are the concrete conventions used in this submission; no claim of full compliance with an external style guide is made.

## 4. Makefile and Compilation

From the `quiz1` directory:

```sh
make main1 test1
```

The shared Makefile defaults to `g++` and C++17. `make` builds all demos and tests; `make clean` removes generated executables. Override the compiler with `make CXX=clang++`. Header dependencies trigger recompilation after edits. `-UNDEBUG` keeps test assertions enabled. See [README.md](README.md) for the local macOS compiler workaround.

## 5. Test Cases and Verification

Run all six functions against `std::sort` on identical copies. Compare entire arrays to verify both ordering and element preservation. Cases include empty/singleton arrays, two-element inputs, duplicates, ascending/descending data, negatives, `INT_MIN`/`INT_MAX`, lengths near 32/64/128, 200 reproducible random cases, and many alternating runs. Random seed: 2026.

```sh
./test1
# Or run every exercise:
make test
```

The tests use `assert`; a failed assertion stops the program with a nonzero exit status. `make sanitize` cleans and rebuilds tests with AddressSanitizer and UndefinedBehaviorSanitizer on a supported compiler.

## 6. Run Outside a Test Case

```sh
make main1
./main1
```

The demo sorts `{5, -2, 9, 1, 5, 0}` with each algorithm and prints `-2 0 1 5 5 9`. Change the `input` initializer in the demo to try another array.

## 7. Code Implementation and Complexity

- [ex1.h](ex1.h): algorithm/class implementations.
- [main1.cpp](main1.cpp): standalone demonstration.
- [test1.cpp](test1.cpp): executable assertions.
- [Makefile](Makefile): compilation and execution targets.

Let `n` be the number of integers. Auxiliary space excludes the input array.

| Algorithm | Best time | Average time | Worst time | Auxiliary space | Stable |
|---|---|---|---|---|---|
| Bubble | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Insertion | O(n) | O(n²) | O(n²) | O(1) | Yes |
| Selection | O(n²) | O(n²) | O(n²) | O(1) | No |
| Merge | O(n log n) | O(n log n) | O(n log n) | O(n) | Yes |
| Heap | O(n log n) | O(n log n) | O(n log n) | O(1) | No |
| Quick | O(n) for all-equal data | O(n log n)* | O(n²) | O(log n) stack | No |

`*` Quicksort's average bound assumes random input ordering; the pivot is deterministic, so adversarial inputs can be quadratic. Recursing only on the smaller side keeps the stack O(log n) even then. Heap sort's listed best bound is an upper bound; all-equal data can finish in O(n) with the early-stop sift used here. Stable algorithms retain the relative order of equal keys by construction; identity-based stability is not observable in an array of plain integers.

## 8. Agentic AI Tooling

OpenAI Codex was used as the agentic AI coding assistant in this workspace.
