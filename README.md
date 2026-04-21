# DuckDB HE (Homomorphic Encryption)

DuckDB with Homomorphic Encryption support using Microsoft SEAL and OpenFHE, integrated into the vectorized execution engine.

## Achievements

### 🏆 Feasibility Study: Vectorized Homomorphic Addition (April 2026)
- **Library Integration:** Successfully integrated **Microsoft SEAL (v4.1.2)** and **OpenFHE (v1.2.0)** using CMake `FetchContent`.
- **Custom Types:** Defined the `HE_INT` type using DuckDB's custom type system (aliased to `VARBINARY` for ciphertext storage).
- **Placeholder Implementation:** Implemented `he_encrypt` and `he_decrypt` scalar functions for PoC verification.
- **Vectorized Kernels:** Implemented a vectorized homomorphic addition kernel (`+` operator) for `HE_INT` columns.
- **Feasibility Confirmed:** Demonstrated that both SEAL and OpenFHE can be seamlessly integrated into DuckDB extensions to enable privacy-preserving analytics.

### 🏆 Privacy-Preserving Analytics: Homomorphic Aggregations (SUM) (April 2026)
- **Aggregations:** Successfully implemented `he_sum` for `HE_INT` types.
- **Grouped Execution:** Full support for `GROUP BY` clauses with encrypted numeric types.
- **Parallel Aggregation:** Optimized for DuckDB's parallel execution engine using the `combine` method.

## Getting Started

### Build Instructions

The extension builds SEAL and OpenFHE from source during the first compilation.

```bash
mkdir build
cd build
cmake ..
make -j$(nproc)
```

### Loading the Extension

Since this is a development extension, it must be loaded with the `-unsigned` flag in DuckDB.

```sql
LOAD 'build/duckdb_he.duckdb_extension';
```

### Usage Example

```sql
-- Create a table with encrypted types
CREATE TABLE sensitive_data (region VARCHAR, encrypted_value HE_INT);

-- Insert encrypted data (using placeholder encryption for PoC)
INSERT INTO sensitive_data VALUES ('North', he_encrypt(100)), ('North', he_encrypt(200)), ('South', he_encrypt(50));

-- Perform vectorized homomorphic addition
SELECT region, he_decrypt(encrypted_value + he_encrypt(50)) as decrypted_value
FROM sensitive_data;

-- Perform homomorphic aggregation with GROUP BY
SELECT region, he_decrypt(he_sum(encrypted_value)) as total
FROM sensitive_data
GROUP BY region;
```

## Technology Stack
- **Core:** DuckDB
- **HE Libraries:** Microsoft SEAL, OpenFHE
- **Scheme:** BGV (Brakerski-Gentry-Vaikuntanathan)
- **Language:** C++17
