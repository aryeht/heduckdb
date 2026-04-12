# Specification: Privacy-Preserving Analytics - Homomorphic Aggregations (SUM)

## Background
With the `HE_INT` type and vectorized addition implemented, the next logical step for privacy-preserving analytics is supporting aggregate functions. `SUM` is the most foundational aggregate, enabling users to compute totals over encrypted datasets.

## Goals
- Implement a custom DuckDB aggregate function `he_sum` for the `HE_INT` type.
- Support parallel aggregation (via the `combine` method).
- Ensure compatibility with the BGV scheme's additive properties.

## Technical Requirements
- **Aggregate State:** A structure capable of holding an intermediate ciphertext sum.
- **Methods:**
    - `initialize`: Create an encrypted zero state.
    - `update`: Add a vector of ciphertexts to the running sum.
    - `combine`: Merge two encrypted states.
    - `finalize`: Output the final ciphertext.
- **Function Name:** `he_sum(HE_INT) -> HE_INT`.

## Success Criteria
- Successful registration of `he_sum` in the DuckDB extension.
- Correct execution of `SELECT he_decrypt(he_sum(col)) FROM encrypted_table`.
- Correct handling of grouped aggregations (e.g., `SELECT grp, he_decrypt(he_sum(col)) FROM t GROUP BY grp`).
