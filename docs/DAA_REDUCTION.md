# Complexity class and reduction mapping

## Decision problem
WHOLE-SHELTER-RELIEF: Given shelters with integer demand d_i, priority-weighted benefit b_i=d_i*p_i, available stock C and target benefit B, does there exist a subset with total demand <= C and total benefit >= B?

Membership in NP: a proposed subset can be checked in O(n) time with integer arithmetic.

The formulation is a restricted 0/1 knapsack problem (benefit is demand times priority). The program uses exact exhaustive enumeration for n<=22 and C<=5000, and a heuristic otherwise. Do not assert a general NP-completeness proof for this restricted form without a valid reduction.

For a standard generalization allowing independent item benefits b_i, the classical 0/1 KNAPSACK decision problem is NP-complete. Map each item weight to shelter demand, item value to independent relief benefit, knapsack capacity to stock, and target value to service target. This mapping is polynomial and preserves yes/no answers.

## Recurrences
- Merge sort: T(n)=2T(n/2)+Theta(n) -> Theta(n log n).
- Binary search: T(n)=T(n/2)+Theta(1) -> Theta(log n).
- Maximum subarray divide/conquer: T(n)=2T(n/2)+Theta(1) -> Theta(n) for the implemented four-summary merge.
- Strassen: T(n)=7T(n/2)+Theta(n^2) -> Theta(n^log2(7)).
- Exhaustive subset allocation: O(n*2^n) time and O(n) auxiliary enumeration state, excluding result storage.
- Dijkstra with binary heap: O((V+E) log V), O(V+E) storage.
- Bellman-Ford: O(VE) time, O(V) distance storage.
- Floyd-Warshall: O(V^3) time, O(V^2) storage.
- Held-Karp TSP: O(n^2*2^n) time, O(n*2^n) storage.

## Production recommendation
For nonnegative road costs, use Dijkstra for single-depot shortest paths. For larger allocation instances, use a bounded-time heuristic and report an explicit optimality limitation; for small instances compare against the exact solver. For real deployment, add vehicle scheduling, multi-commodity flow, robust constraints, and verified data validation.
