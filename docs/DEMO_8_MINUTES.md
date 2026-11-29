# 8-minute evaluation walkthrough

**0:00–0:45 — Problem:** Disaster relief has scarce stock, weighted shelter priorities, and damaged road links. Objective: compare allocation and routing strategies while reporting unmet demand.

**0:45–1:30 — Architecture:** Point to `include/algorithms.hpp`, `include/simulator.hpp`, and `src/main.cpp`. Explain separation between the C++ engine and Qt presentation.

**1:30–3:00 — Normal:** Run Normal operation. Explain priority greedy (partial quantities), exact all-or-nothing allocation, weighted coverage, and minimum-coverage fairness.

**3:00–4:00 — Shock:** Select Capacity shock. Observe lower stock and a removed road pair. Explain rerouting and why shortest-path algorithms agree on nonnegative weights.

**4:00–4:45 — Stress:** Select Large-data stress. Point out 100 shelters, 60 network nodes and the deliberate fallback from exponential enumeration.

**4:45–6:00 — Algorithm lab:** Run Dijkstra, Bellman-Ford, 0/1 knapsack, Ford-Fulkerson, KMP and one branch-and-bound mode. Identify source functions.

**6:00–7:00 — Benchmarks:** Run sorting benchmark. Discuss merge sort O(n log n) worst-case vs quick sort O(n^2) worst-case, memory differences and benchmark limitations.

**7:00–8:00 — Correctness and limitations:** Explain CTest assertions, test edge cases, lack of live GIS, difference in allocation feasible sets, and why no real emergency decisions should rely on this prototype.

**Backup:** If Qt GUI fails, build with `RELIEF_BUILD_GUI=OFF` and run `relief_cli normal`, `relief_cli shock`, `relief_cli stress`.
