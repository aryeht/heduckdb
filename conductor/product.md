# Initial Concept

DuckDB with Homomorphic Encryption support using SEAL or OpenFHE, integrated into the vectorized execution engine while keeping original implementation intact.

# Product Definition

## Target Users
- **Security-conscious data scientists and analysts** who need to perform complex analytical queries on sensitive datasets without exposing the raw data.
- **Developers building privacy-preserving applications** who require a robust, in-process database with built-in homomorphic encryption capabilities.
- **Industries with strict regulatory requirements** (e.g., Finance, Healthcare) that need to maintain data privacy during processing.

## Goals
- **Enable Privacy-Preserving Analytics:** Provide the ability to execute analytical SQL queries directly on encrypted data using homomorphic encryption.
- **High-Performance Execution:** Maintain DuckDB's signature performance by integrating homomorphic operations into its vectorized execution engine.
- **Seamless Integration:** Ensure a smooth developer experience by keeping the core DuckDB implementation intact and providing intuitive encrypted types.
- **Library Agnostic Foundation:** Build a flexible architecture that can leverage powerful HE libraries like SEAL or OpenFHE.

## Key Features
- **Encrypted Numeric Types:** Introduction of specialized types (starting with `HE_INT`) that support homomorphic arithmetic.
- **Custom DuckDB Extension:** A dedicated extension to bridge DuckDB with homomorphic encryption libraries (SEAL/OpenFHE).
- **Vectorized Homomorphic Kernels:** Implementation of homomorphic operations optimized for DuckDB's vectorized processing.

## Technology Choices
- **Homomorphic Encryption Libraries:** A comparative feasibility study will be conducted to evaluate both **Microsoft SEAL** and **OpenFHE** for the best fit.
- **Database Core:** **DuckDB**'s vectorized execution engine will be the primary target for integration.

## Prioritized Operations
- **Basic Arithmetic:** Vectorized Addition (implemented), Subtraction, and Multiplication on encrypted numeric types.
- **Aggregations:** Support for common aggregate functions (starting with `he_sum`) on encrypted columns.