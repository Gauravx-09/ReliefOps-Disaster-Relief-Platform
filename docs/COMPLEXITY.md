# Complexity quick reference

n = items/characters; V = vertices; E = edges; C = numeric capacity; m = pattern length; k = alphabet size.

| Algorithm | Time | Extra space |
|---|---|---|
| Merge sort | best/avg/worst O(n log n) | O(n) |
| Quick sort (middle pivot) | best/avg O(n log n), worst O(n^2) | avg O(log n), worst O(n) stack |
| Binary search iterative/recursive | best O(1), worst O(log n) | O(1) / O(log n) |
| Maximum subarray divide-and-conquer | O(n) with prefix/suffix summary | O(log n) |
| Fast exponentiation | O(log exponent) | O(1) |
| Celebrity elimination + validation | O(n) | O(1) |
| Classical matrix multiply | O(n^3) square | O(n^2) output |
| Strassen | O(n^log2(7)) | O(n^2) typical recursive temporary storage |
| Activity selection | O(n log n) | O(n) |
| Interval partitioning | O(n log n) | O(n) |
| Huffman construction | O(n + k log k) | O(k) |
| Dijkstra binary heap | O((V+E) log V) | O(V+E) |
| Prim binary heap | O(E log V) | O(V+E) |
| Kruskal + DSU | O(E log E) | O(V+E) |
| 0/1 knapsack DP | O(nC) | O(C) |
| Matrix chain | O(n^3) | O(n^2) |
| LCS | O(nm) | O(m) |
| Optimal BST simple DP | O(n^3) | O(n^2) |
| Bellman-Ford | O(VE) | O(V) |
| Floyd-Warshall | O(V^3) | O(V^2) |
| Held-Karp TSP | O(n^2 2^n) | O(n 2^n) |
| N-Queens backtracking | exponential, O(n!) loose bound | O(n) recursion |
| Subset sum backtracking | O(2^n) | O(n) |
| Knapsack branch-and-bound | worst O(2^n) | exponential frontier |
| Ford-Fulkerson via BFS (Edmonds-Karp) | O(V E^2) | O(V^2) matrix |
| Bipartite matching DFS augmenting paths | O(V_left E) | O(V_left+V_right+E) input |
| CRT simple inverse search | O(sum of moduli), overflow risk | O(1) |
| Naive string search | O(nm) | O(1) excluding matches |
| Rabin-Karp | expected O(n+m), worst O(nm) | O(1) excluding matches |
| Finite automaton search | O(m^3 k + n) in this simple transition construction | O(mk) |
| KMP | O(n+m) | O(m) |

**Recurrences:** Merge sort T(n)=2T(n/2)+Theta(n); Strassen T(n)=7T(n/2)+Theta(n^2); fast powering T(n)=T(n/2)+Theta(1). Maximum subarray implementation combines four summaries in O(1), T(n)=2T(n/2)+Theta(1)=Theta(n).

**Production strategy:** For nonnegative roads use Dijkstra, for capacitated networks use max flow, for small indivisible allocation use knapsack DP, for large realistic instances use scalable heuristics or a verified optimization solver. This demo does not claim full operational suitability.
