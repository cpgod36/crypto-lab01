// Phu trach: Long. Thay moi ham "chua cai dat" bang phan cai dat that.
#include "bigint.h"

#include <stdexcept>
#include <string>
#include <utility>

namespace {

[[noreturn]] void chua_cai_dat(const char* ten_ham) {
    throw std::logic_error(std::string("chua cai dat: ") + ten_ham);
}

}  // namespace

BigInt::BigInt() {}

BigInt::BigInt(uint64_t /*value*/) { chua_cai_dat("BigInt(uint64_t)"); }

BigInt BigInt::from_limbs(std::vector<uint32_t> /*limbs*/) { chua_cai_dat("BigInt::from_limbs"); }
BigInt BigInt::from_hex(const std::string& /*text*/) { chua_cai_dat("BigInt::from_hex"); }
BigInt BigInt::from_decimal(const std::string& /*text*/) { chua_cai_dat("BigInt::from_decimal"); }

std::string BigInt::to_hex() const { chua_cai_dat("BigInt::to_hex"); }
std::string BigInt::to_decimal() const { chua_cai_dat("BigInt::to_decimal"); }
const std::vector<uint32_t>& BigInt::limbs() const { return limbs_; }

bool BigInt::is_zero() const { chua_cai_dat("BigInt::is_zero"); }
bool BigInt::is_odd() const { chua_cai_dat("BigInt::is_odd"); }
size_t BigInt::bit_length() const { chua_cai_dat("BigInt::bit_length"); }
bool BigInt::bit(size_t /*index*/) const { chua_cai_dat("BigInt::bit"); }
uint32_t BigInt::mod_small(uint32_t /*divisor*/) const { chua_cai_dat("BigInt::mod_small"); }

int BigInt::compare(const BigInt& /*a*/, const BigInt& /*b*/) { chua_cai_dat("BigInt::compare"); }

void BigInt::divmod(const BigInt& /*a*/, const BigInt& /*b*/, BigInt& /*quotient*/, BigInt& /*remainder*/) {
    chua_cai_dat("BigInt::divmod");
}

bool operator==(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) == 0; }
bool operator!=(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) != 0; }
bool operator<(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) < 0; }
bool operator<=(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) <= 0; }
bool operator>(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) > 0; }
bool operator>=(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) >= 0; }

BigInt operator+(const BigInt& /*a*/, const BigInt& /*b*/) { chua_cai_dat("operator+"); }
BigInt operator-(const BigInt& /*a*/, const BigInt& /*b*/) { chua_cai_dat("operator-"); }
BigInt operator*(const BigInt& /*a*/, const BigInt& /*b*/) { chua_cai_dat("operator*"); }

BigInt operator/(const BigInt& a, const BigInt& b) {
    BigInt quotient, remainder;
    BigInt::divmod(a, b, quotient, remainder);
    return quotient;
}

BigInt operator%(const BigInt& a, const BigInt& b) {
    BigInt quotient, remainder;
    BigInt::divmod(a, b, quotient, remainder);
    return remainder;
}

BigInt operator<<(const BigInt& /*a*/, size_t /*shift*/) { chua_cai_dat("operator<<"); }
BigInt operator>>(const BigInt& /*a*/, size_t /*shift*/) { chua_cai_dat("operator>>"); }

std::ostream& operator<<(std::ostream& out, const BigInt& value) { return out << value.to_decimal(); }

BigInt modular_exponentiation(const BigInt& /*base*/, const BigInt& /*exponent*/, const BigInt& /*mod*/) {
    chua_cai_dat("modular_exponentiation");
}
