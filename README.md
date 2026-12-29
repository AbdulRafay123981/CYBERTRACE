# CYBERTRACE

CYBERTRACE is a single-player 2D network-infiltration strategy game built with C++17 and Qt 6. The project demonstrates core data structures and algorithms through interactive mission mechanics.

## Build

Requirements:
- CMake 3.21 or newer
- Qt 6 Widgets
- C++17 compiler
- Ninja (recommended)

Configure and build on Windows:

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

If CMake cannot locate Qt, set `CMAKE_PREFIX_PATH` to the Qt kit directory.

Run the core tests:

```powershell
ctest --test-dir build --output-on-failure
```

Launch the executable from the build output directory.

## Implemented systems

| Structure / algorithm | Implementation | Purpose |
|---|---|---|
| Graph | Adjacency list | Network topology and node connections |
| Queue | Custom linked queue | BFS frontier |
| BFS | Layer-by-layer traversal | Security trace propagation |
| BST | Custom binary search tree | Ordered account registry |
| AVL | Self-balancing search tree | Balanced account registry |
| Hash table | Separate chaining | Credential lookup |

## Mission 01: First Breach

The player starts at the Entry Gate and captures connected nodes to reach the Registry. The security trace begins at the Security node and advances through the network using BFS. The current mission is a compact introduction to network traversal and capture decisions.

## Planned progression

1. First Breach — graph traversal, capture rules, and BFS trace.
2. Compromised Identity — BST account lookup, successor search, and account revocation.
3. Adaptive Registry — AVL balancing and comparison-count pressure.

The graph, account registry, and credential inventory are separate systems. AVL rotations change only the account tree; they do not change network connections.
