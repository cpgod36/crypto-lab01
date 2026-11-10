// Phu trach: Viet. Thay moi ham "chua cai dat" bang phan cai dat that.
#include "random.h"

#include <stdexcept>
#include <string>

namespace {

[[noreturn]] void chua_cai_dat(const char* ten_ham) {
    throw std::logic_error(std::string("chua cai dat: ") + ten_ham);
}

}  // namespace

void random_init(prng_ctx* /*ctx*/) { chua_cai_dat("random_init"); }

void random_init_fixed(prng_ctx* /*ctx*/, const uint8_t* /*seed*/, size_t /*length*/) {
    chua_cai_dat("random_init_fixed");
}

BigInt random_bits(prng_ctx* /*ctx*/, size_t /*bits*/) { chua_cai_dat("random_bits"); }

BigInt random_range(prng_ctx* /*ctx*/, const BigInt& /*low*/, const BigInt& /*high*/) {
    chua_cai_dat("random_range");
}
