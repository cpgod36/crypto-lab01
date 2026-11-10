// Phu trach: Cao. Thay moi ham "chua cai dat" bang phan cai dat that.
#include "dh.h"

#include <stdexcept>
#include <string>

namespace {

[[noreturn]] void chua_cai_dat(const char* ten_ham) {
    throw std::logic_error(std::string("chua cai dat: ") + ten_ham);
}

}  // namespace

BigInt generate_generator(prng_ctx* /*ctx*/, const BigInt& /*p*/) { chua_cai_dat("generate_generator"); }

BigInt generate_private_key(prng_ctx* /*ctx*/, const BigInt& /*p*/) { chua_cai_dat("generate_private_key"); }

bool is_valid_public_value(const BigInt& /*value*/, const BigInt& /*p*/) { chua_cai_dat("is_valid_public_value"); }
