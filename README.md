
<div align="center">

# 🚨 ReliefOps
### Disaster Relief Supply Distribution Platform

**A C++17 and Qt Widgets desktop application for disaster relief allocation, route planning, logistics simulation, and algorithm analysis.**

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Qt](https://img.shields.io/badge/Qt-6-41CD52?style=for-the-badge&logo=qt&logoColor=white)
![CMake](https://img.shields.io/badge/CMake-Build_System-064F8C?style=for-the-badge&logo=cmake&logoColor=white)
![Status](https://img.shields.io/badge/Status-Educational_Prototype-orange?style=for-the-badge)

**Smarter Algorithms. Better Resource Allocation. Efficient Disaster Response.**

[Overview](#overview) •
[Features](#key-features) •
[Algorithms](#algorithms-implemented) •
[Screenshots](#application-screenshots) •
[Installation](#installation-and-setup)

</div>

---

## 📌 Overview

ReliefOps is a disaster relief supply distribution simulation platform developed using C++17, Qt Widgets, and algorithmic problem-solving techniques.

The project explores how limited emergency resources can be allocated among multiple shelters while considering supply availability, shelter requirements, transportation routes, and delivery constraints.

It combines Data Structures and Algorithms (DAA) with an interactive graphical interface to demonstrate resource allocation strategies, shortest-path calculations, route optimization, and logistics decisions.

The application is intended for educational analysis and simulation rather than real-world emergency dispatch.

---

## 🎯 Project Objectives

- Simulate disaster relief supply distribution.
- Compare resource allocation strategies.
- Analyze shortest routes between depots and shelters.
- Model vehicle capacity and delivery limitations.
- Explore optimization techniques using algorithms.
- Evaluate algorithm performance through benchmarks.
- Provide an interactive GUI for visualization and experimentation.

---

## ✨ Key Features

### 1. Disaster Relief Command Center

- Interactive road-network visualization.
- Multiple disaster simulation scenarios.
- Adjustable available supply.
- Comparison of allocation approaches.
- Shortest-path analysis.
- CSV input and report export.

### 2. Resource Allocation

- Priority-based greedy allocation.
- Whole-shelter greedy allocation.
- Bounded exact allocation.
- Comparison of delivered and unmet supplies.
- Weighted priority and coverage analysis.

### 3. Vehicle Delivery Simulation

- Configurable vehicle capacity.
- Adjustable number of trips.
- Urgency-first delivery strategy.
- Coverage-first delivery strategy.
- Shelter demand and stock constraints.
- Delivery distance and coverage comparison.

### 4. Route Optimization

- Nearest-neighbor heuristic.
- Held-Karp exact algorithm.
- Route-distance comparison.
- Bounded optimization for up to 12 shelters.
- Shortest-road-path-based tour analysis.

### 5. Road Throughput Analysis

- Directed road-capacity networks.
- Editable capacity matrix.
- Maximum-flow computation.
- Ford-Fulkerson approach using Edmonds-Karp.
- Feasible network throughput analysis.

### 6. Algorithm Laboratory

An interactive environment for exploring algorithm implementations, including:

- Sorting and searching algorithms.
- Graph algorithms.
- Greedy algorithms.
- Dynamic programming.
- Divide and conquer.
- Backtracking.
- String matching.
- Matrix operations.
- Combinatorial optimization.

The laboratory supports sample inputs and selected custom input parameters.

### 7. Benchmarking

- Merge Sort performance analysis.
- Quick Sort performance analysis.
- Execution-time comparison.
- Estimated auxiliary-memory analysis.
- Routing algorithm cross-checks.

---

## 🧠 Algorithms Implemented

| Algorithm | Application |
|---|---|
| Dijkstra's Algorithm | Shortest-path calculation |
| Bellman-Ford Algorithm | Shortest-path verification |
| Greedy Allocation | Priority-based resource distribution |
| Bounded Exact Search | Small-instance allocation comparison |
| Nearest Neighbor | Approximate route optimization |
| Held-Karp Algorithm | Exact bounded tour optimization |
| Ford-Fulkerson / Edmonds-Karp | Maximum-flow analysis |
| Merge Sort | Sorting and benchmarking |
| Quick Sort | Sorting and benchmarking |
| Binary Search | Efficient searching |
| Knapsack | Resource optimization demonstrations |
| Dynamic Programming | Optimization problems |

Additional algorithms are available in the Algorithm Laboratory.

---

## 🛠️ Technology Stack

| Component | Technology |
|---|---|
| Programming Language | C++17 |
| Graphical User Interface | Qt 6 Widgets |
| Development Environment | Qt Creator |
| Build System | CMake |
| Testing Framework | CTest |
| Data Handling | CSV and JSON |
| Core Concepts | DAA, Graphs, Greedy Methods, Dynamic Programming |

---

## 📸 Application Screenshots

### 1. Disaster Relief Command Center

Interactive network visualization and comparison of resource allocation strategies.

![ReliefOps Command Center](01-command-center.png)

### 2. Vehicle Delivery Simulation

Comparison of priority-based and coverage-first delivery strategies.

![Vehicle Deliveries](02-vehicle-deliveries.png)

### 3. Algorithm Laboratory

Interactive interface for executing and studying algorithms.

![Algorithm Laboratory](03-algorithm-laboratory.png)

### 4. Road Throughput Analysis

Maximum-flow calculation using the Edmonds-Karp algorithm.

![Road Throughput](04-road-throughput.png)

### 5. Route Optimization

Comparison of nearest-neighbor and Held-Karp route optimization.

![Route Optimization](05-route-optimization.png)

### 6. Algorithm Input Guide

Input formats and examples for algorithm demonstrations.

![Input Guide](06-input-guide.png)

### 7. Performance Benchmarks

Execution-time comparisons and algorithm performance analysis.

![Benchmarks](07-benchmarks.png)

### 8. Scenario Selection

Simulation scenarios for different supply and network conditions.

![Scenario Selection](08-scenario-selection.png)

---

## 🚀 Installation and Setup

### Prerequisites

Before running ReliefOps, install:

- C++17-compatible compiler
- Qt 6 with Qt Widgets
- Qt Creator
- CMake 3.16 or later
- Compatible MinGW or MSVC development kit

### Method 1: Run Using Qt Creator

1. Clone or download this repository.
2. Open Qt Creator.
3. Select **File → Open File or Project**.
4. Choose `CMakeLists.txt`.
5. Select a compatible Qt Desktop kit.
6. Configure the project.
7. Build using `Ctrl + B`.
8. Run using `Ctrl + R`.

### Method 2: Build Using CMake

Clone the repository:

```bash
git clone https://github.com/Gauravx-09/ReliefOps-Disaster-Relief-Platform.git
cd ReliefOps-Disaster-Relief-Platform
```

Configure and build the GUI:

```bash
cmake -S . -B build -DRELIEF_BUILD_GUI=ON
cmake --build build --config Release
```

Run automated tests:

```bash
ctest --test-dir build -C Release --output-on-failure
```

### Build Without Qt

The core algorithms and command-line tools can be built separately:

```bash
cmake -S . -B build-core -DRELIEF_BUILD_GUI=OFF
cmake --build build-core --config Release
ctest --test-dir build-core -C Release --output-on-failure
```

---

## 📂 Project Structure

```text
ReliefOps-Disaster-Relief-Platform/
│
├── src/
│   └── main.cpp
│
├── include/
│   ├── algorithms.hpp
│   ├── logistics.hpp
│   ├── route_planning.hpp
│   ├── scenario_io.hpp
│   └── simulator.hpp
│
├── data/
│   ├── roads.csv
│   └── shelters.csv
│
├── tests/
│
├── tools/
│
├── verification/
│
├── docs/
│
├── 01-command-center.png
├── 02-vehicle-deliveries.png
├── 03-algorithm-laboratory.png
├── 04-road-throughput.png
├── 05-route-optimization.png
├── 06-input-guide.png
├── 07-benchmarks.png
├── 08-scenario-selection.png
│
├── CMakeLists.txt
├── .gitignore
└── README.md
```

---

## 🧪 Testing and Verification

ReliefOps includes automated tests and supporting verification files.

Testing covers:

- Algorithm correctness.
- Route-planning calculations.
- Resource allocation behavior.
- Logistics constraints.
- Regression testing.
- Scenario processing.

The v1.4 release documentation reports successful Qt-free core compilation and six CTest executables in its verification environment.

The Qt GUI has also been demonstrated through local Windows screenshots. These screenshots are not a substitute for independently reproducing the latest build and test results.

---

## 📚 Project Documentation

Detailed project documentation is available:

- [Delivery Model](docs/DELIVERY_MODEL.md)
- [Algorithm Complexity](docs/COMPLEXITY.md)
- [DAA Analysis](docs/DAA_REDUCTION.md)
- [Project Demonstration Guide](docs/DEMO_8_MINUTES.md)
- [Verification Details](docs/VERIFICATION.md)
- [Version 1.4 Release Notes](docs/V14_RELEASE_NOTES.md)
- [Final Project Audit](docs/FINAL_STATUS.md)
- [Viva Questions and Answers](docs/VIVA_QA.md)

---

## ⚠️ Project Limitations

ReliefOps is an educational simulation platform.

- Uses synthetic disaster scenarios rather than live emergency data.
- Does not perform real-world dispatch operations.
- Vehicle delivery uses a simplified depot-to-shelter trip model.
- Route optimization is bounded and is not a complete capacitated vehicle-routing solution.
- Exact allocation uses a documented fallback for larger scenarios.
- Coverage-first allocation is heuristic rather than mathematically guaranteed fair.
- Benchmark memory figures are analytical estimates rather than measured peak RAM.

---

## 🔮 Future Enhancements

Potential future improvements include:

- Real-time disaster information integration.
- Interactive geographic mapping.
- Multi-depot logistics planning.
- Advanced vehicle-routing optimization.
- Dynamic supply and demand updates.
- Improved resource allocation under uncertainty.
- More comprehensive performance visualization.

---

## 🎓 Learning Outcomes

This project demonstrates practical applications of:

- Data Structures and Algorithms.
- Graph theory and shortest-path algorithms.
- Greedy optimization.
- Dynamic programming.
- Resource allocation.
- C++ application development.
- GUI programming using Qt.
- Software testing and benchmarking.

---

<div align="center">

### 🚨 ReliefOps

**Exploring Algorithms for Smarter Disaster-Response Simulations**

Developed using **C++17 | Qt Widgets | CMake | Data Structures & Algorithms**

[View GitHub Repository](https://github.com/Gauravx-09/ReliefOps-Disaster-Relief-Platform)

</div>
