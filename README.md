<div align="center">

# 🚨 ReliefOps
### Disaster Relief Supply Distribution Platform

**A C++17 + Qt Widgets educational simulator for relief allocation, route analysis, and logistics decisions.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white) ![Qt](https://img.shields.io/badge/Qt-Widgets-41CD52?logo=qt&logoColor=white) ![CMake](https://img.shields.io/badge/Build-CMake-064F8C?logo=cmake&logoColor=white) ![Status](https://img.shields.io/badge/Status-Educational%20Prototype-orange)

[Overview](#overview) · [Features](#features) · [Quick-start](#quick-start) · [Project-structure](#project-structure) · [Limitations](#limitations)

</div>

## Overview

ReliefOps explores how algorithmic decision-making can support the distribution of limited emergency supplies across shelters connected by a road network. The application provides a native desktop dashboard to compare allocation approaches, inspect route choices, simulate constraints, and study algorithm behavior.

> **Scope:** This is an educational simulation using synthetic scenarios, **not** a real-world emergency dispatch system.

## Features

- **Scenario simulation:** Normal operations, stock shock with a blocked road, and a larger stress scenario.
- **Resource allocation:** Compare priority-greedy allocation against bounded exact enumeration, with clearly documented differences in feasible assignments.
- **Vehicle deliveries:** Explore urgency-first and coverage-first heuristics with stock, vehicle capacity, trip limits, and reachability constraints.
- **Route optimization:** Compare nearest-neighbor tours with bounded exact Held–Karp tours for the same selected shelters (up to 12 stops).
- **Road throughput:** Analyze capacity-constrained maximum flow on an editable directed graph.
- **Algorithm laboratory:** Explore 34 selectable algorithm demonstrations with input guidance and JSON parameter overrides.
- **Benchmarking and verification:** Sorting benchmarks, CTest suites, scenario tools, and sample verification outputs.
- **Data exchange:** Basic CSV scenario input, CSV/JSON reporting, and GUI text-report export.

## Technology

| Area | Tools |
|---|---|
| Language | C++17 |
| Desktop GUI | Qt 6 Widgets |
| Build and testing | CMake, CTest |
| Inputs and reports | CSV, JSON, text |
| Algorithms | Graphs, greedy methods, bounded exact search, sorting, and more |

## Quick start

### Desktop GUI (Windows / Qt Creator)

1. Install **Qt 6 with Qt Widgets**, a matching **MinGW or MSVC compiler kit**, and **CMake**.
2. Open `CMakeLists.txt` in Qt Creator and select the matching desktop kit.
3. Configure with `RELIEF_BUILD_GUI=ON` (default), then build the `ReliefOps` target.
4. Run from Qt Creator. Select a scenario and choose **Run scenario and compare**.

From a Qt-enabled terminal:

```bash
cmake -S . -B build -DRELIEF_BUILD_GUI=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

### Portable core (Qt not required)

```bash
cmake -S . -B build-core -DRELIEF_BUILD_GUI=OFF
cmake --build build-core --config Release
ctest --test-dir build-core -C Release --output-on-failure
```

The project also includes console scenario, delivery, and benchmark tools. Their executable paths depend on your build generator and configuration.

## Project structure

```text
ReliefOps/
├── include/          # Algorithms, simulation, routing, logistics, I/O
├── src/              # Qt Widgets desktop application
├── data/             # Sample shelter and road datasets
├── tests/            # Automated checks and regression tests
├── tools/            # Scenario, delivery, and benchmark runners
├── verification/     # Example verification outputs
├── docs/             # Complexity, audit, demo, and viva notes
├── CMakeLists.txt     # Build configuration
└── README.md
```

## Documentation

- [Delivery model](docs/DELIVERY_MODEL.md)
- [Complexity notes](docs/COMPLEXITY.md)
- [Algorithm analysis](docs/DAA_REDUCTION.md)
- [Eight-minute demo guide](docs/DEMO_8_MINUTES.md)
- [Verification notes](docs/VERIFICATION.md)
- [Latest release notes](docs/V14_RELEASE_NOTES.md)
- [Final audit and limitations](docs/FINAL_STATUS.md)

## Verification status

The package's v1.4 release notes report that the **Qt-free C++17 core build and six CTest executables passed** in its verification environment. **The latest Qt GUI revision was not compiled on Windows in that environment**; build and test it locally before claiming a verified Windows release.

## Limitations

- Synthetic, deterministic scenarios; no live emergency feeds, geospatial mapping, authentication, or actual dispatch.
- Simplified vehicle delivery model: one depot and one shelter per trip, not a complete capacitated vehicle-routing solver.
- Exact allocation is bounded and uses a greedy fallback for larger cases; greedy and exact allocation can have different feasible sets.
- Coverage-first delivery is a heuristic, not a formal fairness optimizer.
- Benchmark storage figures are estimates, not measured peak process memory.

## Screenshots

GUI screenshots will be added after confirming the latest build runs locally. Suggested captures: dashboard, allocation comparison, vehicle deliveries, route optimization, and algorithm laboratory.

---

<div align="center">

**ReliefOps — Exploring algorithms for smarter disaster-response simulations.**

[Repository](https://github.com/Gauravx-09/ReliefOps-Disaster-Relief-Platform)

</div>

