# ReliefOps — Disaster Relief Supply Distribution Platform

DAA CSEG3053_4 | C++17 | Qt Widgets | Individual demonstration project

## What is included

- Native Qt Widgets dashboard with scenario selector, road-network diagram, allocation comparison, exportable text report, algorithm laboratory, and sorting benchmarks.
- Header-only C++17 library implementing 34 selectable syllabus algorithm demonstrations.
- Three deterministic scenarios: normal, stock shock with blocked road, and large-data stress.
- CMake build, CTest checks, console scenario runner for verification, and viva notes.

## Windows installation and launch

1. Install **Qt 6** (Qt Widgets and the MinGW or MSVC kit matching your compiler), **CMake**, and a C++17 compiler. Use Qt Creator if available.
2. Open `CMakeLists.txt` in Qt Creator. Choose your installed desktop Qt kit.
3. Configure with `RELIEF_BUILD_GUI=ON` (default), build the `ReliefOps` target, and run it from Qt Creator.
4. For a standalone Windows distribution, run Qt's `windeployqt` on the built `ReliefOps.exe` from the matching Qt kit. Qt runtime DLLs are not included in this source archive.
5. Select a scenario and click **Run scenario and compare**. Try changing available supply. Explore the Algorithm Laboratory and Benchmarks tabs.

Command-line build from a Qt-enabled terminal:

```powershell
cmake -S . -B build -DRELIEF_BUILD_GUI=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

If Qt is unavailable, verify the portable algorithm core:

```powershell
cmake -S . -B build-core -DRELIEF_BUILD_GUI=OFF
cmake --build build-core --config Release
ctest --test-dir build-core -C Release --output-on-failure
```

Run `relief_cli normal`, `relief_cli shock`, or `relief_cli stress` from the output folder.

## Scope and important limits

This is an educational simulator, **not** a deployment-ready humanitarian dispatch system. It uses deterministic synthetic data, no geospatial coordinates, no authentication, and no live dispatch. The graph is directed for shortest paths, while MST algorithms interpret arcs as undirected links. The dashboard displays a schematic network, not a geographic map.

The exact allocation demonstration enumerates complete-shelter assignments for at most 22 shelters and stock at most 5000; larger instances deliberately use a priority-greedy fallback. The greedy method permits partial shelter deliveries, whereas exact enumeration requires full demand or none: **their feasible sets differ**, so a direct quality comparison is illustrative, not an apples-to-apples approximation ratio. Fairness is the minimum demand-coverage fraction and is reported, not enforced as an optimization constraint.

The laboratory uses fixed sample inputs for explainability. To experiment with other inputs, modify the sample expressions in `src/main.cpp` and rebuild. The CSV/JSON data loader and CSV/JSON exporter described in the broad project proposal are **not implemented** in this version; the GUI exports a text report. Benchmarks currently cover merge sort versus quick sort and show elapsed microseconds; peak memory measurement is not implemented.

## Repository layout

- `include/algorithms.hpp`: algorithm implementations
- `include/simulator.hpp`: scenario model, allocations, reports
- `src/main.cpp`: Qt Widgets GUI
- `tests/test.cpp`: algorithm and scenario checks
- `tools/scenario_runner.cpp`: Qt-free diagnostic runner
- `docs/`: demo, viva, complexity and verification notes
- `data/`: example CSV data

## Academic integrity

Review and explain the algorithms before submitting. Your evaluator may ask you to modify a sample input or trace intermediate states. Credit any AI assistance according to your institution's rules.

## Updated evaluation build
- `include/scenario_io.hpp`: basic shelter/road CSV folder import, summary CSV and JSON exports.
- `tests/test_extended.cpp`: seeded randomized tests, independent small-instance oracle and I/O checks.
- `tools/benchmark.cpp`: reproducible sorting CSV benchmark (auxiliary memory estimate, not measured RSS).
- `docs/FINAL_STATUS.md`: authoritative verified/unverified feature checklist.
- `docs/DAA_REDUCTION.md`: recurrences, complexity-class framing and reduction mapping.
- Qt laboratory accepts comma-separated integer lists for sort/search/max-subarray; other algorithms use samples.

**Build and test core without Qt:** `cmake -S . -B build -DRELIEF_BUILD_GUI=OFF && cmake --build build && ctest --test-dir build --output-on-failure`.
**Build GUI:** install Qt Widgets, then configure with `-DRELIEF_BUILD_GUI=ON` in Qt Creator. Windows GUI was not compiled in the verification environment.

## Vehicle delivery tab (latest revision)
The **Vehicle Deliveries** tab compares urgency-first and coverage-first dispatch under vehicle trip limits, capacity limits, finite stock, and road reachability. You can change vehicle capacity and trips per vehicle. See `docs/DELIVERY_MODEL.md` for assumptions, invariants and complexity. The stress scenario now uses 101 nodes for 100 shelters so that shelter-to-node mapping is valid.

## Repeatable checks
```sh
cmake -S . -B build-core -DRELIEF_BUILD_GUI=OFF
cmake --build build-core --config Debug
ctest --test-dir build-core -C Debug --output-on-failure
./build-core/relief_bench > benchmark.csv
./build-core/relief_delivery_cli > delivery_results.txt
```
On Windows, open `CMakeLists.txt` in Qt Creator and choose the installed Desktop Qt MinGW kit; select the `ReliefOps` run target. Run the tests in Qt Creator or with `ctest` from the build directory. **The revised GUI must be built on Windows again** because the build confirmed by the user was for an earlier ZIP.

## Latest audit
See `docs/RECHECK_2026-11-20.md` for the newest fixes, tests and explicit limitations. The latest revision has **not** been compiled with Qt on Windows in this environment; please rebuild it in Qt Creator.

## v1.3 updated project

The **Algorithm Laboratory** supports optional JSON parameter overrides for all 34 displayed algorithms. Use the **Input Guide** tab for examples. The **Road Throughput** tab computes a capacity-constrained maximum flow on an editable directed graph. The **Benchmarks** tab reports timings, correctness flags and *estimated* auxiliary storage (not measured peak RAM). See `docs/FINAL_V13_AUDIT.md` for verification scope and remaining limitations.

## v1.4 additions
The **Route Optimization** tab compares a nearest-neighbor tour with a bounded exact Held-Karp tour over the same selected shelters. See `docs/V14_RELEASE_NOTES.md` for changes, verification and limitations.
