# Specification: Feasibility Study - Vectorized Homomorphic Addition for `HE_INT`

## Background
DuckDB is a powerful in-process analytical database that uses a vectorized execution engine. Homomorphic Encryption (HE) allows performing computations on encrypted data without decryption. Integrating HE into DuckDB's vectorized engine could enable high-performance, privacy-preserving analytics.

## Goals
- Evaluate the feasibility of integrating Microsoft SEAL and OpenFHE into DuckDB as an extension.
- Implement a proof-of-concept (PoC) for a new encrypted type `HE_INT` based on the BGV scheme.
- Implement a vectorized homomorphic addition kernel that works with DuckDB's `Vector` objects.
- Compare the integration experience and performance potential of SEAL vs. OpenFHE.

## Technical Requirements
- **FHE Scheme:** BGV (Brakerski-Gentry-Vaikuntanathan).
- **Encrypted Type:** `HE_INT` (Mapping to a byte array or specialized object in DuckDB).
- **Operations:** `HE_INT + HE_INT` (Homomorphic Addition).
- **Integration:** DuckDB Extension API.
- **Libraries:** Microsoft SEAL and OpenFHE (via CMake FetchContent).

## Success Criteria
- Successful build of a DuckDB extension that includes SEAL/OpenFHE.
- Ability to create a table with `HE_INT` columns.
- Correct execution of a SQL query performing addition on `HE_INT` columns (e.g., `SELECT col1 + col2 FROM encrypted_table`).
- A comparison report detailing the findings for both libraries.
