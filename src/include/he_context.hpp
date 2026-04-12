#pragma once

#include <memory>
#include <string>
#include <vector>

namespace duckdb {

enum class HELibrary {
    SEAL,
    OPENFHE
};

class HEContext {
public:
    virtual ~HEContext() = default;
    virtual std::string GetLibraryName() const = 0;
    
    // For PoC, we keep it simple. Real impl would have more methods.
    static std::unique_ptr<HEContext> Create(HELibrary library);
};

} // namespace duckdb
