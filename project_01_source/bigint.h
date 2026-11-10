// Phu trach: Long.
// So nguyen lon khong dau, bieu dien theo co so 2^32, limb thap nhat dung truoc.
// Bat bien: khong co limb 0 o dau cao; so 0 la vector rong.
#ifndef LAB01_BIGINT_H
#define LAB01_BIGINT_H

#include <cstddef>
#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

class BigInt {
public:
    BigInt();
    BigInt(uint64_t value);  // khong explicit de viet duoc BigInt x = 2; hay p - 2

    // Tu bo cac limb 0 o dau cao.
    static BigInt from_limbs(std::vector<uint32_t> limbs);
    // Nem std::invalid_argument neu chuoi rong hoac co ky tu khong hop le.
    static BigInt from_hex(const std::string& text);
    static BigInt from_decimal(const std::string& text);

    std::string to_hex() const;      // chu thuong, khong co "0x"; so 0 la "0"
    std::string to_decimal() const;  // so 0 la "0"
    const std::vector<uint32_t>& limbs() const;

    bool is_zero() const;
    bool is_odd() const;
    size_t bit_length() const;  // so 0 co 0 bit
    bool bit(size_t index) const;
    uint32_t mod_small(uint32_t divisor) const;  // nem std::domain_error neu divisor = 0

    static int compare(const BigInt& a, const BigInt& b);  // -1, 0, 1
    // Nem std::domain_error neu b = 0.
    static void divmod(const BigInt& a, const BigInt& b, BigInt& quotient, BigInt& remainder);

private:
    std::vector<uint32_t> limbs_;
};

bool operator==(const BigInt& a, const BigInt& b);
bool operator!=(const BigInt& a, const BigInt& b);
bool operator<(const BigInt& a, const BigInt& b);
bool operator<=(const BigInt& a, const BigInt& b);
bool operator>(const BigInt& a, const BigInt& b);
bool operator>=(const BigInt& a, const BigInt& b);

BigInt operator+(const BigInt& a, const BigInt& b);
BigInt operator-(const BigInt& a, const BigInt& b);  // nem std::underflow_error neu a < b
BigInt operator*(const BigInt& a, const BigInt& b);
BigInt operator/(const BigInt& a, const BigInt& b);
BigInt operator%(const BigInt& a, const BigInt& b);
BigInt operator<<(const BigInt& a, size_t shift);
BigInt operator>>(const BigInt& a, size_t shift);

// In dang thap phan.
std::ostream& operator<<(std::ostream& out, const BigInt& value);

// (base^exponent) mod mod. Nem std::domain_error neu mod = 0; mod = 1 cho ket qua 0.
BigInt modular_exponentiation(const BigInt& base, const BigInt& exponent, const BigInt& mod);

#endif
