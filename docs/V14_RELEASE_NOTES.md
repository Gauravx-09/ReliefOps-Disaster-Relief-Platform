# ReliefOps v1.4 - final consolidated improvement pass

## Added
- Route Optimization tab: nearest-neighbor versus exact Held-Karp for bounded tours of up to 12 shelters. This compares the same visit set and objective, and reports tour order and distance. It is **not** a full capacitated vehicle routing solver.
- Independent route tests including zero stops, directed roads, disconnected roads, and heuristic-versus-exact quality.

## Fixed
- Matrix multiplication lab now prints **every row**, not just the first two.
- Road-throughput tab validates square capacity matrices and destination-node bounds before computing.
- Lab JSON numeric inputs reject fractional and out-of-range integer values for scalar and list inputs.
- N-Queens and Held-Karp GUI inputs have explicit practical bounds to avoid accidental unresponsive demonstrations.
- Network rendering guards against division by zero if a malformed graph has zero nodes.

## Verification
- CMake C++17 build with RELIEF_BUILD_GUI=OFF: passed.
- Six CTest test executables: passed.
- The Qt Widgets GUI is source-only and **not compiled in this Linux environment**, because Qt development headers and libraries are unavailable. Windows Qt 6.12 MinGW build remains unverified for this revision.
- This release retains the existing documented constraints: simplified fleet assignment, road-throughput separate from fleet optimization, and analytical rather than measured peak memory in GUI benchmark.

## Windows build
1. Extract the archive, open ReliefOps/CMakeLists.txt in Qt Creator.
2. Select Desktop Qt 6.12 MinGW 64-bit and configure.
3. Build (Ctrl+B) and run (Ctrl+R). All new GUI functionality is source code in src/main.cpp.
4. For automated tests, use Qt Creator's Tests view or run ctest --output-on-failure in the build folder.
