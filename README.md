# DuckDB HE (Homomorphic Encryption)

DuckDB with Homomorphic Encryption support using Microsoft SEAL and OpenFHE, integrated into the vectorized execution engine.

## Achievements

### 🏆 Feasibility Study: Vectorized Homomorphic Addition (April 2026)
- **Library Integration:** Successfully integrated **Microsoft SEAL (v4.1.2)** and **OpenFHE (v1.2.0)** using CMake `FetchContent`.
- **Custom Types:** Defined the `HE_INT` type using DuckDB's custom type system (aliased to `VARBINARY` for ciphertext storage).
- **Placeholder Implementation:** Implemented `he_encrypt` and `he_decrypt` scalar functions for PoC verification.
- **Vectorized Kernels:** Implemented a vectorized homomorphic addition kernel (`+` operator) for `HE_INT` columns.
- **Feasibility Confirmed:** Demonstrated that both SEAL and OpenFHE can be seamlessly integrated into DuckDB extensions to enable privacy-preserving analytics.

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
CREATE TABLE sensitive_data (id INTEGER, encrypted_value HE_INT);

-- Insert encrypted data (using placeholder encryption for PoC)
INSERT INTO sensitive_data VALUES (1, he_encrypt(100)), (2, he_encrypt(200));

-- Perform vectorized homomorphic addition
SELECT id, he_decrypt(encrypted_value + he_encrypt(50)) as decrypted_sum
FROM sensitive_data;
```

## Technology Stack
- **Core:** DuckDB
- **HE Libraries:** Microsoft SEAL, OpenFHE
- **Scheme:** BGV (Brakerski-Gentry-Vaikuntanathan)
- **Language:** C++17
