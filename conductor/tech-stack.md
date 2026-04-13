# Technology Stack

## Core Technologies
- **Programming Language:** **C++** (C++17 or later, as per DuckDB's requirements)
- **Database Core:** **DuckDB**
- **Extension Framework:** **DuckDB Extension API**
- **Build System:** **CMake**

## Homomorphic Encryption Libraries
- **Microsoft SEAL:** Successfully integrated and evaluated for its ease of use and stability.
- **OpenFHE:** Successfully integrated and evaluated for its comprehensive set of FHE schemes (BGV).
- **Integration Approach:** **CMake FetchContent** will be used to automatically download and build the selected HE library (SEAL/OpenFHE) during the project's build process to ensure a self-contained and reproducible environment.

## FHE Schemes & Operations
- **Primary Scheme:** **BGV (Brakerski-Gentry-Vaikuntanathan)** will be prioritized for its efficient integer arithmetic and suitability for DuckDB's workloads.
- **Target Operations:** Arithmetic (Add, Sub, Mul) and aggregations (he_sum (implemented), Avg) on encrypted numeric types.

## Development & Testing Tools
- **Testing Framework:** **DuckDB's internal testing infrastructure** (e.g., `sqllogictest`) for SQL integration and custom C++ unit tests for homomorphic kernels.
- **Version Control:** **Git**