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

static void HEEncryptFunction(DataChunk &args, ExpressionState &state, Vector &result) {
    auto &input = args.data[0];
    UnaryExecutor::Execute<int64_t, string_t>(input, result, args.size(), [&](int64_t val) {
        // Placeholder: store as raw binary integer
        return StringVector::AddString(result, (const char *)&val, sizeof(int64_t));
    });
}

static void HEDecryptFunction(DataChunk &args, ExpressionState &state, Vector &result) {
    auto &input = args.data[0];
    UnaryExecutor::Execute<string_t, int64_t>(input, result, args.size(), [&](string_t blob) {
        // Placeholder: read from raw binary integer
        if (blob.GetSize() != sizeof(int64_t)) {
            throw InternalException("HE_INT blob size mismatch");
        }
        return *((int64_t *)blob.GetData());
    });
}

static void HEAdditionFunction(DataChunk &args, ExpressionState &state, Vector &result) {
    auto &left = args.data[0];
    auto &right = args.data[1];
    BinaryExecutor::Execute<string_t, string_t, string_t>(left, right, result, args.size(), [&](string_t l, string_t r) {
        if (l.GetSize() != sizeof(int64_t) || r.GetSize() != sizeof(int64_t)) {
            throw InternalException("HE_INT blob size mismatch in addition");
        }
        int64_t left_val = *((int64_t *)l.GetData());
        int64_t right_val = *((int64_t *)r.GetData());
        int64_t sum = left_val + right_val;
        return StringVector::AddString(result, (const char *)&sum, sizeof(int64_t));
    });
}

struct HESumState {
    int64_t value;
    bool isset;
};

static void HESumInitialize(const AggregateFunction &function, data_ptr_t state_ptr) {
    auto &state = *((HESumState *)state_ptr);
    state.value = 0;
    state.isset = false;
}

static void HESumUpdate(Vector inputs[], AggregateInputData &aggr_input_data, idx_t input_count, Vector &state_vector, idx_t count) {
    auto &input = inputs[0];
    UnifiedVectorFormat input_data;
    input.ToUnifiedFormat(count, input_data);

    UnifiedVectorFormat state_data;
    state_vector.ToUnifiedFormat(count, state_data);

    auto inputs_ptr = (string_t *)input_data.data;
    auto states_ptr = (HESumState **)state_data.data;

    for (idx_t i = 0; i < count; i++) {
        auto input_idx = input_data.sel->get_index(i);
        if (!input_data.validity.RowIsValid(input_idx)) {
            continue;
        }
        auto state_idx = state_data.sel->get_index(i);
        auto &state = *states_ptr[state_idx];

        if (inputs_ptr[input_idx].GetSize() != sizeof(int64_t)) {
            throw InternalException("HE_INT blob size mismatch in he_sum update");
        }
        int64_t val = *((int64_t *)inputs_ptr[input_idx].GetData());
        if (!state.isset) {
            state.value = val;
            state.isset = true;
        } else {
            // Homomorphic Addition placeholder
            state.value += val;
        }
    }
}

static void HESumCombine(Vector &state_vector, Vector &combined_vector, AggregateInputData &aggr_input_data, idx_t count) {
    UnifiedVectorFormat state_data;
    state_vector.ToUnifiedFormat(count, state_data);

    UnifiedVectorFormat combined_data;
    combined_vector.ToUnifiedFormat(count, combined_data);

    auto states_ptr = (HESumState **)state_data.data;
    auto combined_ptr = (HESumState **)combined_data.data;

    for (idx_t i = 0; i < count; i++) {
        auto state_idx = state_data.sel->get_index(i);
        auto combined_idx = combined_data.sel->get_index(i);
        auto &state = *states_ptr[state_idx];
        auto &combined = *combined_ptr[combined_idx];

        if (!state.isset) {
            continue;
        }
        if (!combined.isset) {
            combined.value = state.value;
            combined.isset = true;
        } else {
            // Homomorphic Addition placeholder
            combined.value += state.value;
        }
    }
}

static void HESumFinalize(Vector &state_vector, AggregateInputData &aggr_input_data, Vector &result, idx_t count, idx_t offset) {
    UnifiedVectorFormat state_data;
    state_vector.ToUnifiedFormat(count, state_data);
    auto states_ptr = (HESumState **)state_data.data;

    auto result_data = FlatVector::GetData<string_t>(result);
    auto &result_validity = FlatVector::Validity(result);

    for (idx_t i = 0; i < count; i++) {
        auto state_idx = state_data.sel->get_index(i);
        auto &state = *states_ptr[state_idx];
        auto result_idx = i + offset;

        if (!state.isset) {
            result_validity.SetInvalid(result_idx);
        } else {
            result_data[result_idx] = StringVector::AddString(result, (const char *)&state.value, sizeof(int64_t));
        }
    }
}

void DuckDBHEExtension::Load(DuckDB &db) {
    auto version_func = ScalarFunction("duckdb_he_version", {}, LogicalType::VARCHAR, DuckDBHEVersionFunction);
    ExtensionUtil::RegisterFunction(*db.instance, version_func);

    // Define the HE_INT type as a binary type
    // This allows it to store encrypted ciphertext blobs
    LogicalType he_int_type(LogicalTypeId::BLOB);
    he_int_type.SetAlias("HE_INT");
    ExtensionUtil::RegisterType(*db.instance, "HE_INT", he_int_type);

    // Register he_encrypt and he_decrypt
    auto encrypt_func = ScalarFunction("he_encrypt", {LogicalType::BIGINT}, he_int_type, HEEncryptFunction);
    ExtensionUtil::RegisterFunction(*db.instance, encrypt_func);

    auto decrypt_func = ScalarFunction("he_decrypt", {he_int_type}, LogicalType::BIGINT, HEDecryptFunction);
    ExtensionUtil::RegisterFunction(*db.instance, decrypt_func);

    // Register homomorphic addition (+)
    auto add_func = ScalarFunction("+", {he_int_type, he_int_type}, he_int_type, HEAdditionFunction);
    ExtensionUtil::AddFunctionOverload(*db.instance, add_func);

    // Register he_sum aggregate function
    auto he_sum = AggregateFunction("he_sum", {he_int_type}, he_int_type,
                                    AggregateFunction::StateSize<HESumState>,
                                    HESumInitialize,
                                    HESumUpdate, HESumCombine, HESumFinalize,
                                    FunctionNullHandling::DEFAULT_NULL_HANDLING);
    ExtensionUtil::RegisterFunction(*db.instance, he_sum);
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
