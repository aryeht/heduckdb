# Product Guidelines

## Coding Standards
- **DuckDB Core Consistency:** Adhere strictly to DuckDB's internal coding conventions and C++ patterns for seamless integration.
- **Minimal External Footprint:** Encapsulate all HE-specific logic within a clean extension interface to keep the DuckDB core untouched.
- **Performance-Centric Implementation:** Prioritize vectorized operations and efficient memory management, even if it adds complexity.
- **Library Agnostic Interface:** Design internal abstractions that can easily bridge multiple homomorphic encryption libraries (SEAL/OpenFHE).

## Testing Strategy
- **Unit Testing for Kernels:** Individual tests for each homomorphic operation (Add, Sub, Mul) on encrypted vectors to ensure mathematical correctness.
- **SQL Integration Testing:** End-to-end SQL tests verifying the behavior of encrypted types and functions within DuckDB queries.
- **Performance Benchmarking:** Regular testing to monitor and optimize the performance impact of HE operations on vectorized execution.

## Documentation Focus
- **Technical Spec for Homomorphic Vector Kernels:** Deep dive into how HE operations are integrated into the DuckDB engine for future maintainers.
- **User Guide for Encrypted Types:** Clear, concise instructions on how to define and use encrypted columns in SQL queries for end-users.
- **Contribution Guide for Future Extensions:** Documentation on how to add support for more HE libraries or operations to ensure extensibility.

## Visual and Terminology Identity
- **Primary Branding:** The project will be referred to as **DuckDB HE (Homomorphic Encryption)**.
- **Terminology:** Use descriptive terms for encrypted types and functions (e.g., `HE_INT`, `HE_SUM`) to avoid ambiguity.