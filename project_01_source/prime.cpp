// Phu trach: Viet. Thay moi ham "chua cai dat" bang phan cai dat that.
#include "prime.h"

#include <stdexcept>
#include <string>

namespace {

[[noreturn]] void chua_cai_dat(const char* ten_ham) {
    throw std::logic_error(std::string("chua cai dat: ") + ten_ham);
}

}  // namespace

bool is_probable_prime(prng_ctx* /*ctx*/, const BigInt& /*n*/, int /*rounds*/) {
    chua_cai_dat("is_probable_prime");
}

BigInt generate_safe_prime(prng_ctx* /*ctx*/, size_t /*bitsize*/, int /*rounds*/) {
    chua_cai_dat("generate_safe_prime");
}
