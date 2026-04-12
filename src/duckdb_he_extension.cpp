#define DUCKDB_EXTENSION_MAIN

#include "duckdb_he_extension.hpp"
#include "duckdb.hpp"
#include "duckdb/common/exception.hpp"
#include "duckdb/main/extension_util.hpp"
#include "duckdb/function/scalar_function.hpp"

#include "he_context.hpp"

namespace duckdb {

static void DuckDBHEVersionFunction(DataChunk &args, ExpressionState &state, Vector &result) {
    auto &version_vector = result;
    version_vector.SetVectorType(VectorType::CONSTANT_VECTOR);
    auto data = ConstantVector::GetData<string_t>(version_vector);
    
    auto seal_ctx = HEContext::Create(HELibrary::SEAL);
    auto openfhe_ctx = HEContext::Create(HELibrary::OPENFHE);
    
    std::string version = "v0.0.1-poc (";
    version += seal_ctx->GetLibraryName() + " & " + openfhe_ctx->GetLibraryName() + " initialized)";
    
    data[0] = StringVector::AddString(version_vector, version);
}

void DuckDBHEExtension::Load(DuckDB &db) {
    auto version_func = ScalarFunction("duckdb_he_version", {}, LogicalType::VARCHAR, DuckDBHEVersionFunction);
    ExtensionUtil::RegisterFunction(*db.instance, version_func);

    // Define the HE_INT type as a binary type
    // This allows it to store encrypted ciphertext blobs
    LogicalType he_int_type(LogicalTypeId::BLOB);
    he_int_type.SetAlias("HE_INT");
    ExtensionUtil::RegisterType(*db.instance, "HE_INT", he_int_type);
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
