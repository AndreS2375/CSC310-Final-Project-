# Hash Table vs. BST Map

A C++17 project comparing a hash table and an ordinary binary search tree map.

## Implemented features

- `HashTable`: string-to-integer map using separate chaining.
- `BSTMap`: string-to-integer map using an ordinary, non-self-balancing BST.
- Insert, search, and delete operations in both structures.
- Hash collision demonstration using a forced single-bucket mode.
- Unbalanced BST demonstration using sorted insertion.
- Tree-height, maximum-chain-length, load-factor, in-order traversal, and approximate memory reporting.
- Benchmarks for 100, 1,000, 10,000, and 100,000 randomized keys.
- CSV output in `benchmark_results.csv`.

## Build and run in GitHub Codespaces

Open a terminal in the repository root and run:

```bash
cmake -S . -B build
cmake --build build
./build/hash_vs_tree
```

If CMake is not installed in your Codespace, use the direct compiler command:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Wpedantic \
    -Iinclude src/main.cpp src/HashTable.cpp src/BSTMap.cpp src/Benchmark.cpp \
    -o hash_vs_tree

./hash_vs_tree
```

## Output

The program prints:
1. A basic correctness demonstration.
2. A forced-collision hash-table test.
3. A sorted-input BST height test.
4. Timings for insert, search, and delete.

It also creates `benchmark_results.csv` in the current working directory.

## Important interpretation notes

- Average hash-table operation time is expected to be O(1) when keys are distributed well and the load factor is controlled. Worst-case operations can be O(n) when many keys collide.
- This project uses an ordinary BST, not an AVL or red-black tree. Its operations are O(log n) when its height is O(log n), but can degrade to O(n) when the tree becomes skewed.
- The memory values are estimates, not exact measurements of process memory.
- Timing results depend on the machine, compiler, build mode, and workload. Use the values produced by your own run in your report and slides. Do not invent or copy sample timing values.
