# Q3: Max-Heap Removal

## 1. Requirements

Extend Exercise 2 to support deletion. Interpret “remove an element” as the standard max-heap operation: remove and return the root (the current maximum), rather than deletion by a supplied value or index.

`RemovableMaxHeap` publicly inherits `MaxHeap`, reusing `Add`, `Top`, `Size`, and `IsEmpty`. Its new method is `int Remove()`.

1. Throw `std::out_of_range` if the heap is empty.
2. Save the root value for the return value.
3. If only one node exists, release it and set the size to zero.
4. Otherwise move the last node's value to the root and release that last node.
5. Decrement the size, then swap downward with the larger child until heap order is restored.

Removing the last level-order node preserves completeness; choosing the larger child restores the max-heap property. The heap can be reused after it becomes empty.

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
make main3 test3
```

The shared Makefile defaults to `g++` and C++17. `make` builds all demos and tests; `make clean` removes generated executables. Override the compiler with `make CXX=clang++`. Header dependencies trigger recompilation after edits. `-UNDEBUG` keeps test assertions enabled. See [README.md](README.md) for the local macOS compiler workaround.

## 5. Test Cases and Verification

Verify empty removal throws, singleton removal empties the heap, and reinsertion works. Compare 3,000 seeded interleaved add/remove operations with `std::priority_queue<int>`, then drain both heaps and compare every removed value. Include duplicates, negatives, and integer extremes. Check size, maximum, emptiness, parent links, complete-tree shape, and parent/child ordering after mutations.

```sh
./test3
# Or run every exercise:
make test
```

The tests use `assert`; a failed assertion stops the program with a nonzero exit status. `make sanitize` cleans and rebuilds tests with AddressSanitizer and UndefinedBehaviorSanitizer on a supported compiler.

## 6. Run Outside a Test Case

```sh
make main3
./main3
```

The demo adds `5, 2, 9, 1, 7`, then prints removed maxima: `9 7 5 2 1`. Edit the initializer to try other inputs.

## 7. Code Implementation and Complexity

- [ex3.h](ex3.h): algorithm/class implementations.
- [main3.cpp](main3.cpp): standalone demonstration.
- [test3.cpp](test3.cpp): executable assertions.
- [Makefile](Makefile): compilation and execution targets.

The implementation includes `ex2.h` and extends its class.

`Remove` takes O(log n) worst-case time and O(1) working space: locate the last node, unlink it, and sift the replacement root down. Removing the only node takes O(1). The heap occupies O(n) total storage. Insertion remains O(log n); inspection methods remain O(1).


## 8. Agentic AI Tooling

OpenAI Codex was used as the agentic AI coding assistant in this workspace.
