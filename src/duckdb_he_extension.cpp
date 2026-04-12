#define DUCKDB_EXTENSION_MAIN

#include "duckdb_he_extension.hpp"
#include "duckdb.hpp"
#include "duckdb/common/exception.hpp"
#include "duckdb/main/extension_util.hpp"
#include "duckdb/function/scalar_function.hpp"

#include "seal/seal.h"
#include "openfhe.h"

namespace duckdb {

static void DuckDBHEVersionFunction(DataChunk &args, ExpressionState &state, Vector &result) {
    auto &version_vector = result;
    version_vector.SetVectorType(VectorType::CONSTANT_VECTOR);
    auto data = ConstantVector::GetData<string_t>(version_vector);
    
    // Minimal SEAL usage to verify linking
    seal::EncryptionParameters parms(seal::scheme_type::bgv);
    
    // Minimal OpenFHE usage to verify linking
    lbcrypto::CryptoContext<lbcrypto::DCRTPoly> cc;
    
    data[0] = StringVector::AddString(version_vector, "v0.0.1-poc (SEAL & OpenFHE integrated)");
}

void DuckDBHEExtension::Load(DuckDB &db) {
    auto version_func = ScalarFunction("duckdb_he_version", {}, LogicalType::VARCHAR, DuckDBHEVersionFunction);
    ExtensionUtil::RegisterFunction(*db.instance, version_func);
}

std::string DuckDBHEExtension::Name() {
	return "duckdb_he";
}

std::string DuckDBHEExtension::Version() const {
	return "v0.0.1";
}

} // namespace duckdb

extern "C" {

DUCKDB_EXTENSION_API void duckdb_he_init(duckdb::DatabaseInstance &db) {
    duckdb::DuckDB db_wrapper(db);
    db_wrapper.LoadExtension<duckdb::DuckDBHEExtension>();
}

DUCKDB_EXTENSION_API const char *duckdb_he_version() {
	return "v0.0.1";
}
}
