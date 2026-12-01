# Q4: Bonus Sorting Algorithms

## 1. Requirements

Implement `TimSort(Array&)`, `ShellSort(Array&)`, and `BucketSort(Array&)` for ascending integer sorting, including empty arrays, duplicates, negatives, and integer extremes.

- **TimSort:** An educational TimSort variant that detects natural runs, reverses strictly descending runs, extends short runs to a computed minrun with insertion sort, and merges adjacent runs using run-stack size invariants. It checks both top triples during collapse. It omits production optimizations such as galloping and binary insertion; it is not merely a fixed-block merge sort.
- **Shell sort:** Gapped insertion sort with gaps `n/2, n/4, ..., 1` using integer division.
- **Bucket sort:** Find minimum and maximum, allocate `k = min(n, maximum - minimum + 1)` buckets, and map values using equal-width integer intervals. Sort each bucket with insertion sort and concatenate in bucket order. Use 64-bit arithmetic for the range and offsets to support `INT_MIN` through `INT_MAX` on the tested 32-bit-int platform.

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
make main4 test4
```

The shared Makefile defaults to `g++` and C++17. `make` builds all demos and tests; `make clean` removes generated executables. Override the compiler with `make CXX=clang++`. Header dependencies trigger recompilation after edits. `-UNDEBUG` keeps test assertions enabled. See [README.md](README.md) for the local macOS compiler workaround.

## 5. Test Cases and Verification

Use the shared sorting suite to compare all three algorithms against `std::sort`: boundaries, duplicates, negatives, full-range extremes, sorted/reverse-sorted data, 200 seeded random inputs, minrun-adjacent lengths, and many alternating natural runs. These cases exercise run detection/merging, gapped insertion, and bucket boundaries. Full-array equality verifies values are neither lost nor duplicated; tests do not prove asymptotic complexity or identity-based stability.

```sh
./test4
# Or run every exercise:
make test
```

The tests use `assert`; a failed assertion stops the program with a nonzero exit status. `make sanitize` cleans and rebuilds tests with AddressSanitizer and UndefinedBehaviorSanitizer on a supported compiler.

## 6. Run Outside a Test Case

```sh
make main4
./main4
```

The demo sorts `{5, -2, 9, 1, 5, 0}` with each algorithm and prints `-2 0 1 5 5 9`. Change the `input` initializer in the demo to try another array.

## 7. Code Implementation and Complexity

- [ex4.h](ex4.h): algorithm/class implementations.
- [main4.cpp](main4.cpp): standalone demonstration.
- [test4.cpp](test4.cpp): executable assertions.
- [Makefile](Makefile): compilation and execution targets.

The implementation includes `ex1.h` to reuse insertion and merge helpers.

Let `n` be the input size and `k` the number of buckets. Space excludes the input.

| Algorithm | Best time | Average / expected time | Worst time | Auxiliary space | Stable |
|---|---|---|---|---|---|
| TimSort variant | O(n) | O(n log n) | O(n log n) | O(n) | Yes |
| Shell sort, halving gaps | O(n log n) | Depends on input distribution; O(n²) upper bound | O(n²) | O(1) | No |
| Bucket sort | O(n + k) | O(n + k) under approximately uniform distribution | O(n² + k) | O(n + k) | Yes |

TimSort scans an already sorted or strictly descending input as one run, giving linear best time. Minrun is bounded by 64, so short-run insertion work is O(n); the balanced merge policy gives O(n log n) worst time. This implementation allocates an n-element merge buffer even for a single run.

Shell sort's bounds depend on the gap sequence. No universal average exponent is claimed for the halving sequence used here; even sorted input scans O(log n) gaps.

Bucket sort costs O(n + k + Σ mᵢ²) as an upper bound, where mᵢ is bucket i's occupancy, because each bucket uses insertion sort. Uniform occupancy with this bucket count gives expected linear time. Highly skewed inputs can place almost all distinct values in one bucket and force quadratic insertion work. The 64-bit range avoids allocating a bucket for every possible integer. Equal values enter the same bucket in input order and insertion sort preserves that order.

## 8. Agentic AI Tooling

OpenAI Codex was used as the agentic AI coding assistant in this workspace.
