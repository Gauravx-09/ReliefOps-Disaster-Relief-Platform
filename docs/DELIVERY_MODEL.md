# Vehicle delivery model and algorithm ownership

## Model
- `Scenario.stock`: integer number of available supply units at one depot (node 0).
- Shelter `i` maps to road node `i+1` (a stated simplifying assumption). `nodes >= shelters+1` is required.
- A `Vehicle` has a per-trip capacity and a maximum number of trips.
- A trip carries supplies to **one** reachable shelter and returns to the depot. Cost is twice the shortest road distance.
- Directed roads have nonnegative weights; blocked roads are omitted from the graph. No path => no delivery.
- Stock and demand cannot be exceeded. Negative costs, bad endpoints and invalid vehicle data are rejected.

## Strategies
1. **Urgency-first**: sort shelters by descending priority and fill demand using the next available vehicle trip.
2. **Coverage-first**: choose a reachable shelter with the lowest fraction of demand fulfilled, breaking ties by priority. Deliver up to a quarter of its demand per trip to distribute opportunities.

These are **feasible heuristics**, not proven optimal for a shared objective. Compare delivered units, minimum coverage and round-trip distance; do not claim one universally dominates.

## Complexity
Let `V` be road vertices, `E` directed roads, `S` shelters and `T` total permitted vehicle trips.
- One Dijkstra shortest-path pass: `O((V+E) log V)` time, `O(V+E)` memory.
- Priority-first scheduling: `O(S log S + T*S)` time, `O(S+T)` additional storage after graph search.
- Coverage-first scheduling: `O(T*S)` time, `O(S+T)` additional storage after graph search.
- Worst-case time for both including graph: `O((V+E)log V + S log S + T*S)`.

## Correctness invariants
`0 <= delivered[i] <= demand[i]`; `sum(delivered) <= stock`; each trip `0 < units <= vehicle.capacity`; each vehicle uses at most `trips` trips; unreachable shelter gets zero units. Tests assert these invariants.
