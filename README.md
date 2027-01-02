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

The player starts at the Entry Gate and captures connected nodes to reach the Registry. The security trace begins at the Security node and advances through the network using BFS.

Capturing the Data Store unlocks an account audit. The BST finds the smallest active account ID greater than 35 using `lowerBound(36)`. The player then verifies the account through a separate AVL registry before revoking it. Revocation removes the account from both indexes, weakens the firewall rating, and stalls subsequent security-trace propagation.

The AVL registry uses the same account records but maintains balance through rotations. It is a separate account index; AVL rotations do not change network connections.

## Current gameplay sequence

1. Capture the Data Store.
2. Select **AUDIT ACCOUNT INDEX** to locate the compromised account using the BST.
3. Select **VERIFY WITH AVL INDEX** to confirm the account in the balanced registry.
4. Select **REVOKE COMPROMISED ID** to remove the account from both indexes.
5. Capture the Registry to finish the mission.

The credential hash table is implemented and tested in the core library; its gameplay integration is a remaining task.
