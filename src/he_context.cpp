#include "he_context.hpp"
#include "seal/seal.h"
#include "openfhe.h"

namespace duckdb {

class SEALHEContext : public HEContext {
public:
    SEALHEContext() {
        seal::EncryptionParameters parms(seal::scheme_type::bgv);
        size_t poly_modulus_degree = 8192;
        parms.set_poly_modulus_degree(poly_modulus_degree);
        parms.set_coeff_modulus(seal::CoeffModulus::BFVDefault(poly_modulus_degree));
        parms.set_plain_modulus(seal::PlainModulus::Batching(poly_modulus_degree, 20));
        
        context_ = std::make_unique<seal::SEALContext>(parms);
    }

    std::string GetLibraryName() const override {
        return "SEAL";
    }

private:
    std::unique_ptr<seal::SEALContext> context_;
};

class OpenFHEHEContext : public HEContext {
public:
    OpenFHEHEContext() {
        lbcrypto::CCParams<lbcrypto::CryptoContextBGVRNS> parameters;
        parameters.SetMultiplicativeDepth(2);
        parameters.SetPlaintextModulus(65537);

        context_ = lbcrypto::GenCryptoContext(parameters);
        context_->Enable(lbcrypto::PKE);
        context_->Enable(lbcrypto::KEYSWITCH);
        context_->Enable(lbcrypto::LEVELEDSHE);
    }

    std::string GetLibraryName() const override {
        return "OpenFHE";
    }

private:
    lbcrypto::CryptoContext<lbcrypto::DCRTPoly> context_;
};

std::unique_ptr<HEContext> HEContext::Create(HELibrary library) {
    switch (library) {
    case HELibrary::SEAL:
        return std::make_unique<SEALHEContext>();
    case HELibrary::OPENFHE:
        return std::make_unique<OpenFHEHEContext>();
    default:
        return nullptr;
    }
}

} // namespace duckdb
