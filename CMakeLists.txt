cmake_minimum_required(VERSION 3.20)

project(duckdb_he)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# DuckDB related configuration
# For the feasibility study, we assume DuckDB is available either through find_package or by having it as a dependency.
# In many DuckDB extension setups, we link against the DuckDB library.

# For this PoC, let's try to FetchContent DuckDB if not found, or assume it's in a specific location.
# However, the tech-stack only mentioned FetchContent for SEAL/OpenFHE.

include(FetchContent)

# Fetch DuckDB
FetchContent_Declare(
  duckdb
  GIT_REPOSITORY https://github.com/duckdb/duckdb.git
  GIT_TAG v1.1.3 # Using a stable version
)
FetchContent_MakeAvailable(duckdb)

set(EXTENSION_NAME "duckdb_he")
set(EXTENSION_SOURCES 
    src/duckdb_he_extension.cpp
)

add_library(${EXTENSION_NAME}_static STATIC ${EXTENSION_SOURCES})
target_include_directories(${EXTENSION_NAME}_static PUBLIC src/include)
target_link_libraries(${EXTENSION_NAME}_static PRIVATE duckdb_static)

# Create the loadable extension
add_library(${EXTENSION_NAME} MODULE ${EXTENSION_SOURCES})
target_include_directories(${EXTENSION_NAME} PUBLIC src/include)
target_link_libraries(${EXTENSION_NAME} PRIVATE duckdb_static)
set_target_properties(${EXTENSION_NAME} PROPERTIES PREFIX "")
set_target_properties(${EXTENSION_NAME} PROPERTIES SUFFIX ".duckdb_extension")
