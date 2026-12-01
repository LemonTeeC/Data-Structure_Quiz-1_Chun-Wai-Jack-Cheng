# Q2: Max-Heap Insertion

## 1. Requirements

Implement `MaxHeap` with explicit left and right children. Its shape is a complete binary tree: levels fill from left to right. Each parent value is at least as large as its children's values.

| Method | Behavior |
|---|---|
| `Add(int value)` | Insert one value, allowing duplicates and negative values |
| `Top() const` | Read the maximum; throw on an empty heap |
| `Size() const` | Return the number of nodes |
| `IsEmpty() const` | Report whether the heap is empty |

Only `Add` is required by the exercise; the small inspection methods support demos and verification. Each node owns its left and right children with `std::unique_ptr` and stores a non-owning parent pointer. Locate the insertion position using the bits of its 1-based complete-tree index. Attach the node, then swap values upward while the heap property is violated. Copying is disabled to prevent accidental shallow ownership copies.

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
make main2 test2
```

The shared Makefile defaults to `g++` and C++17. `make` builds all demos and tests; `make clean` removes generated executables. Override the compiler with `make CXX=clang++`. Header dependencies trigger recompilation after edits. `-UNDEBUG` keeps test assertions enabled. See [README.md](README.md) for the local macOS compiler workaround.

## 5. Test Cases and Verification

Use `std::priority_queue<int>` as the reference maximum and size. Test an empty heap, invalid `Top`, singleton insertion, duplicates, negative values, integer extremes, 1,000 seeded random insertions, and an increasing sequence that forces bubbling upward. After insertions, traverse the explicit tree to verify heap order, parent pointers, node count, and completeness (no occupied child position after a gap).

```sh
./test2
# Or run every exercise:
make test
```

The tests use `assert`; a failed assertion stops the program with a nonzero exit status. `make sanitize` cleans and rebuilds tests with AddressSanitizer and UndefinedBehaviorSanitizer on a supported compiler.

## 6. Run Outside a Test Case

```sh
make main2
./main2
```

The demo adds `5, 2, 9, 1, 7` and prints each current maximum and size. The maxima are `5, 5, 9, 9, 9`. Edit the initializer to try other inputs.

## 7. Code Implementation and Complexity

- [ex2.h](ex2.h): algorithm/class implementations.
- [main2.cpp](main2.cpp): standalone demonstration.
- [test2.cpp](test2.cpp): executable assertions.
- [Makefile](Makefile): compilation and execution targets.

`Add` takes O(log n) worst-case time: locating the parent and bubbling upward each traverse at most the tree height. A new node uses O(1) additional storage; the entire heap uses O(n). The navigation and upward loops use O(1) working space. `Top`, `Size`, and `IsEmpty` take O(1). Automatic destruction visits O(n) nodes with O(log n) recursive stack depth because the tree is complete.


## 8. Agentic AI Tooling

OpenAI Codex was used as the agentic AI coding assistant in this workspace.
