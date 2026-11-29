# ReliefOps v1.3 - final implementation and verification audit

## Evidence-backed results

- The existing v1.2 GUI was built and launched on the student's Windows Qt 6.12 MinGW system (user-supplied screenshots).
- v1.3 changes have been compiled and tested for the **C++ core only** in the available Linux environment, without Qt. The updated Windows GUI must be rebuilt separately; it is **not** claimed verified.
- The new randomized cross-check test compares sorting against `std::sort`, maximum subarray against a quadratic brute-force oracle, knapsack and three branch-and-bound variants against enumeration, four text searches against naive matching, and Dijkstra against Bellman-Ford on nonnegative graphs.
- CTest Release: 5/5 tests passed. No claim of exhaustive verification.
- ZIP CRC integrity checked at packaging.

## Newly completed

1. Algorithm Laboratory now accepts optional JSON overrides for the listed algorithms, with a visible Input Guide tab. Existing comma-separated input remains available for sorting, search and maximum subarray.
2. Road Throughput tab: editable directed capacity matrix, depot-to-destination maximum-flow computation using the existing Ford-Fulkerson/Edmonds-Karp algorithm. This is **separate** from delivery planning, not a claim of integrated capacitated vehicle routing.
3. Benchmark tab now includes correctness flags, theoretical auxiliary-space estimates clearly labeled **not measured peak RAM**, and Dijkstra vs Bellman-Ford consistency on the active scenario.
4. New randomized oracle-based regression tests and documentation.

## Explicit limitations

- Not a globally optimal multi-vehicle routing solver. Trips are depot-to-single-shelter round trips.
- Road throughput flow is not coupled to vehicle schedules, stock, or travel times.
- Benchmark memory values are analytical estimates, not measured peak memory.
- Exact whole-shelter allocation is bounded to small cases; the large stress case uses a documented greedy fallback.
- Input fields do not automatically prevent all mathematically unreasonable values (e.g., integer overflow in unbounded power calculations). Use bounded values in the viva.
- C++ algorithm implementations are educational; industrial-grade production deployment requires additional security, data quality and scalability work.
- Windows GUI build and runtime checks for v1.3 are outstanding. The user should open `CMakeLists.txt` with Qt 6.12 MinGW and build.

## Demonstration order (8 minutes)

1. 0:00-1:00: Explain disaster-relief problem, shelter demand, depot, and graph model.
2. 1:00-2:15: Command Center: normal and capacity-shock scenarios; compare greedy and exact where applicable.
3. 2:15-3:45: Vehicle Deliveries: compare priority and coverage-first; explain fairness versus travel distance.
4. 3:45-4:45: Road Throughput: edit a capacity matrix and compute max flow.
5. 4:45-6:15: Algorithm Laboratory: custom JSON for knapsack, graph and text matching; run sample algorithms.
6. 6:15-7:15: Benchmarks: time and auxiliary-memory estimates, correctness flags.
7. 7:15-8:00: Discuss correctness tests, limitations and production choices.

## Build

Windows Qt Creator: File > Open File or Project > `CMakeLists.txt`; choose Desktop Qt 6.12 MinGW 64-bit; configure; Ctrl+B; select `ReliefOps`; Ctrl+R.

Core-only portable verification:

```sh
cmake -S . -B build-core -DRELIEF_BUILD_GUI=OFF -DCMAKE_BUILD_TYPE=Release
cmake --build build-core
ctest --test-dir build-core --output-on-failure
```
