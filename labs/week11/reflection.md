# Week 11 — Reflection

1. State worst-case time for edge lookup, insertion and removal for both representations; justify the duplicate-check cost.

Matrix (AdjacencyMatrixGraph): Lookup, insert, and remove are all O(1). Direct indexing (u * n_ + v) checks duplicates in O(1) time before writing.

Unsorted list (AdjacencyListGraph): Lookup, insert, and remove are all O(deg(u)),or O(V) worst case. Because adj_[u] is unsorted and no parallel edges are allowed, add_edge must scan adj_[u] linearly to rule out duplicates before push_back.

2. Explain why sorted `neighbors` output costs more than raw list iteration. Compare with matrix row scanning.

Matrix: Scanning row u across 0..V-1 always takes Θ(V) time regardless of degree, but already visits vertices in ascending order without sorting. Sparse graphs like to sort a small adjacency list; dense graphs like the Θ(V) matrix scan without logV sort overhead.

Unsorted list: Raw iteration over adj_[u] is O(deg(u)). Returning a sorted copy takes O(deg(u)) to copy plus O(deg(u)logdeg(u)) to sort (O(VlogV) worst case).

3. For V=10,000 and E=20,000, estimate byte-matrix cell memory and directed-list adjacency entries (ignore container overhead). Which representation would you choose for frequent neighbour scans?

Byte matrix: 
10,000 ^2× 1 byte=  100,000,000 bytes(= ~100 MB)
Directed list entries: 
20,000× 8 bytes = 160,000 bytes (=~ 160 KB)

Choice: Use the adjacency list. Average out-degree is E/V=2, so scanning a matrix row wastes ~10,000 checks for ~2 neighbors, while the list uses ~600x less memory and stays cache-friendly.

4. What invariant fails if an undirected insertion updates only one endpoint? How does a self-loop affect logical edge count?

Broken invariant: Updating only one endpoint breaks symmetry ((u,v)∈E⟺(v,u)∈E). has_edge(u, v) and has_edge(v, u) disagree, neighbors(v) misses u, and remove_edge(v, u) fails to delete the edge.

Self-loop count: A self-loop (u, u) is one logical edge, so edges_ increases by 1 in both directed and undirected graphs. In an undirected adjacency list, insert u once into adj_[u] so neighbors(u) has no duplicates and remove_edge(u, u) erases it cleanly.

5. Describe one test that distinguishes a directed graph from an undirected graph.

Create a graph with at least 2 vertices, call add_edge(0, 1), and check has_edge(1, 0). In a directed graph it is false; in an undirected graph it is true.