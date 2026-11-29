# Technical viva — 4-minute preparation

**Why Dijkstra?** Greedy settling of minimum tentative distance is correct for nonnegative weights; binary heap O((V+E) log V), space O(V+E). Negative weights invalidate its guarantee.

**Why Bellman-Ford?** Relax all edges up to V-1 times; detects reachable negative cycles. O(VE), space O(V). For ordinary road distances, Dijkstra is generally faster.

**Why compare greedy and exact allocation?** They illustrate runtime/decision tradeoffs. This simulator's greedy permits partial deliveries and exact enumeration does not; state this difference explicitly, rather than claiming optimality on the same feasible set.

**Why knapsack?** Choose indivisible consignments under a vehicle capacity. Dynamic programming O(nC) time, O(C) space; pseudo-polynomial in numeric capacity.

**How does Ford-Fulkerson work?** Find augmenting paths in residual graph, push bottleneck capacity, update reverse arcs. Implemented using BFS (Edmonds-Karp), O(V E^2) time and O(V^2) residual-matrix storage.

**What is an MST?** Minimum-weight connected spanning tree in an undirected graph. Prim uses a frontier; Kruskal sorts edges and uses DSU. A minimum spanning tree is not necessarily a shortest path tree.

**Why KMP?** Prefix-function prevents rechecking matched characters; O(n+m) time and O(m) additional memory.

**What is branch and bound?** Search partial candidate solutions and prune using an optimistic upper bound. FIFO uses queue order, LIFO stack order, least-cost/best-bound chooses the strongest bound. All can be exponential in worst case.

**Why Held-Karp?** Exact TSP dynamic programming O(n^2 2^n) time and O(n 2^n) space, bounded here to n<=16.

**How is correctness checked?** Known-output assertions, independent Dijkstra/Bellman-Ford agreement, Strassen/classical agreement, and scenario invariants stock >= allocated and unmet >= 0.

**What is NP-hard?** Optimization knapsack and TSP are NP-hard; decision versions are NP-complete. A polynomial-time reduction maps instances of a known hard problem to the target while preserving yes/no answers.

**Reduction example:** SUBSET SUM to 0/1 KNAPSACK decision: for each number a_i, create an item with weight=value=a_i, set capacity=B and target value=B. A subset totaling B exists iff a knapsack solution of weight <= B and value >= B exists.

**Likely modification request:** Change stock, change road weights, remove a road, add a shelter, or modify the lab's KMP pattern and rebuild. Be able to trace the chosen algorithm.
