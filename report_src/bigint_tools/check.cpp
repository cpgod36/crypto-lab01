// Kiem tra hop dong BigInt ma harness dong lenh khong the hien duoc.
#include "bigint.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <type_traits>
#include <utility>

namespace {
size_t checks = 0;
void require(bool condition) {
    ++checks;
    if (!condition) throw std::runtime_error("BigInt contract check failed");
}
template<class Error, class Function> void throws(Function function) {
    bool caught = false;
    try { function(); } catch (const Error&) { caught = true; }
    require(caught);
}
}

int main() {
    static_assert(std::is_same<decltype(std::declval<BigInt&>().limbs()),
                  const std::vector<uint32_t>&>::value, "Read-only limbs");
    require(BigInt::from_limbs({}).is_zero());
    require(BigInt::from_limbs({0, 0, 0}).limbs().empty());
    require(BigInt::from_limbs({1, 0, 0}) == BigInt(1));
    require(BigInt::from_limbs({0, 1, 0}).bit_length() == 33);
    for (const std::string text : {"", "0x", "0X", "12g4", "-5", "+5", " 1", "1 ", "1\n", "0x 1"})
        throws<std::invalid_argument>([&] { BigInt::from_hex(text); });
    for (const std::string text : {"", "12a", "-5", "+5", " 1", "1 ", "1\n", "0x10"})
        throws<std::invalid_argument>([&] { BigInt::from_decimal(text); });
    require(BigInt::from_hex("0X00aBcD").to_hex() == "abcd");
    require(BigInt::from_decimal("00012345678901234567890").to_decimal() == "12345678901234567890");
    require(BigInt::from_hex("000").is_zero());
    require(BigInt::from_decimal("000").is_zero());
    throws<std::underflow_error>([] { BigInt(1) - BigInt(2); });
    throws<std::domain_error>([] { BigInt(5) / BigInt(); });
    throws<std::domain_error>([] { BigInt(5) % BigInt(); });
    throws<std::domain_error>([] { BigInt(5).mod_small(0); });
    throws<std::domain_error>([] { modular_exponentiation(2, 0, 0); });
    require(modular_exponentiation(5, 0, 1).is_zero());
    require(modular_exponentiation(0, 0, 7) == BigInt(1));
    const BigInt bits = BigInt::from_limbs({1, 0x80000000});
    for (size_t i = 0; i < 128; ++i) require(bits.bit(i) == (i == 0 || i == 63));
    require(!bits.bit(std::numeric_limits<size_t>::max()));
    require((bits >> std::numeric_limits<size_t>::max()).is_zero());
    std::ostringstream out;
    out << BigInt(123456789);
    require(out.str() == "123456789");
    // Truong hop cu the buoc Knuth D phai cong tra (D6).
    const BigInt u = BigInt::from_limbs({0, 0, 0x80000000, 0x7fffffff});
    const BigInt v = BigInt::from_limbs({1, 0, 0x80000000});
    BigInt q, r;
    BigInt::divmod(u, v, q, r);
    require(q == BigInt(0xfffffffe));
    require(r == BigInt::from_hex("7fffffffffffffff00000002"));
    require(q * v + r == u && r < v);
    // Cho phep dau ra trung doi tuong voi dau vao.
    for (const auto& pair : {std::make_pair(BigInt(3), BigInt(7)),
                            std::make_pair(BigInt(100), BigInt(7)), std::make_pair(u, v)}) {
        BigInt a = pair.first, b = pair.second;
        BigInt::divmod(a, b, a, b);
        require(a == pair.first / pair.second && b == pair.first % pair.second);
    }
    std::cout << "BigInt contract checks: " << checks << "/" << checks << " passed\n";
}
