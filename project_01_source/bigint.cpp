// Phu trach: Long. So nguyen khong am, co so 2^32.
#include "bigint.h"

#include <algorithm>
#include <stdexcept>
#include <utility>

BigInt::BigInt() {}

BigInt BigInt::from_limbs(std::vector<uint32_t> limbs) {
    while (!limbs.empty() && limbs.back() == 0) limbs.pop_back();
    BigInt value;
    value.limbs_ = std::move(limbs);
    return value;
}

const std::vector<uint32_t>& BigInt::limbs() const { return limbs_; }

BigInt::BigInt(uint64_t value) {
    if (value > 0) {
        limbs_.push_back(static_cast<uint32_t>(value & 0xFFFFFFFFULL));
        uint32_t high = static_cast<uint32_t>(value >> 32);
        if (high > 0) {
            limbs_.push_back(high);
        }
    }
}

bool BigInt::is_zero() const {
    return limbs_.empty();
}

bool BigInt::is_odd() const {
    return !limbs_.empty() && ((limbs_[0] & 1U) != 0);
}

size_t BigInt::bit_length() const {
    if (limbs_.empty()) return 0;
    size_t bits = (limbs_.size() - 1) * 32;
    uint32_t top = limbs_.back();
    int top_bits = 0;
    while (top > 0) {
        top_bits++;
        top >>= 1;
    }
    return bits + static_cast<size_t>(top_bits);
}

bool BigInt::bit(size_t index) const {
    size_t limb_idx = index / 32;
    if (limb_idx >= limbs_.size()) return false;
    size_t bit_idx = index % 32;
    return ((limbs_[limb_idx] >> bit_idx) & 1U) != 0;
}

int BigInt::compare(const BigInt& a, const BigInt& b) {
    if (a.limbs_.size() < b.limbs_.size()) return -1;
    if (a.limbs_.size() > b.limbs_.size()) return 1;
    for (size_t i = a.limbs_.size(); i > 0; --i) {
        if (a.limbs_[i - 1] < b.limbs_[i - 1]) return -1;
        if (a.limbs_[i - 1] > b.limbs_[i - 1]) return 1;
    }
    return 0;
}

std::string BigInt::to_hex() const {
    if (is_zero()) return "0";
    static const char hex_chars[] = "0123456789abcdef";
    std::string res;

    uint32_t top = limbs_.back();
    std::string top_str;
    while (top > 0) {
        top_str += hex_chars[top & 0xFU];
        top >>= 4;
    }
    std::reverse(top_str.begin(), top_str.end());
    res += top_str;

    for (size_t i = limbs_.size() - 1; i > 0; --i) {
        uint32_t val = limbs_[i - 1];
        for (int b = 28; b >= 0; b -= 4) {
            res += hex_chars[(val >> b) & 0xFU];
        }
    }
    return res;
}

uint32_t BigInt::mod_small(uint32_t divisor) const {
    if (divisor == 0) throw std::domain_error("mod_small: chia cho 0");
    if (is_zero()) return 0;
    uint64_t rem = 0;
    for (size_t i = limbs_.size(); i > 0; --i) {
        rem = ((rem << 32) | static_cast<uint64_t>(limbs_[i - 1])) % divisor;
    }
    return static_cast<uint32_t>(rem);
}

std::string BigInt::to_decimal() const {
    if (is_zero()) return "0";
    BigInt temp = *this;
    std::vector<uint32_t> chunks;
    while (!temp.is_zero()) {
        uint32_t rem = temp.mod_small(1000000000U);
        chunks.push_back(rem);
        temp = temp / BigInt(1000000000ULL);
    }

    std::string res = std::to_string(chunks.back());
    for (size_t i = chunks.size() - 1; i > 0; --i) {
        std::string s = std::to_string(chunks[i - 1]);
        res.append(9 - s.size(), '0');
        res += s;
    }
    return res;
}

BigInt BigInt::from_hex(const std::string& text) {
    size_t start = 0;
    if (text.size() >= 2 && text[0] == '0' && (text[1] == 'x' || text[1] == 'X')) start = 2;
    if (start == text.size()) throw std::invalid_argument("from_hex: chuoi rong");
    std::vector<uint32_t> limbs((text.size() - start + 7) / 8, 0);
    for (size_t i = start; i < text.size(); ++i) {
        const char c = text[i];
        uint32_t digit;
        if (c >= '0' && c <= '9') digit = static_cast<uint32_t>(c - '0');
        else if (c >= 'a' && c <= 'f') digit = static_cast<uint32_t>(c - 'a' + 10);
        else if (c >= 'A' && c <= 'F') digit = static_cast<uint32_t>(c - 'A' + 10);
        else throw std::invalid_argument("from_hex: ky tu khong phai chu so hex");
        const size_t offset = text.size() - 1 - i;
        limbs[offset / 8] |= digit << ((offset % 8) * 4);
    }
    return from_limbs(std::move(limbs));
}

BigInt BigInt::from_decimal(const std::string& text) {
    if (text.empty()) throw std::invalid_argument("from_decimal: chuoi rong");
    for (char c : text) {
        if (c < '0' || c > '9') throw std::invalid_argument("from_decimal: ky tu khong phai chu so thap phan");
    }
    BigInt result;
    size_t pos = 0;
    size_t count = text.size() % 9;
    if (count == 0) count = 9;
    while (pos < text.size()) {
        uint32_t chunk = 0;
        for (size_t i = 0; i < count; ++i) chunk = chunk * 10 + static_cast<uint32_t>(text[pos++] - '0');
        result = result * BigInt(1000000000) + BigInt(chunk);
        count = 9;
    }
    return result;
}

bool operator==(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) == 0; }

bool operator!=(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) != 0; }

bool operator<(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) < 0; }

bool operator<=(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) <= 0; }

bool operator>(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) > 0; }

bool operator>=(const BigInt& a, const BigInt& b) { return BigInt::compare(a, b) >= 0; }

BigInt operator+(const BigInt& value, const BigInt& other) {
    std::vector<uint32_t> result_limbs;
    size_t n = std::max(value.limbs().size(), other.limbs().size());
    result_limbs.reserve(n + 1);
    uint64_t carry = 0;
    for (size_t i = 0; i < n || carry > 0; ++i) {
        uint64_t a = (i < value.limbs().size()) ? static_cast<uint64_t>(value.limbs()[i]) : 0ULL;
        uint64_t b = (i < other.limbs().size()) ? static_cast<uint64_t>(other.limbs()[i]) : 0ULL;
        uint64_t sum = a + b + carry;
        result_limbs.push_back(static_cast<uint32_t>(sum & 0xFFFFFFFFULL));
        carry = sum >> 32;
    }
    return BigInt::from_limbs(std::move(result_limbs));
}

BigInt operator-(const BigInt& value, const BigInt& other) {
    if (value < other) {
        throw std::underflow_error("operator-: ket qua am");
    }
    std::vector<uint32_t> result_limbs;
    result_limbs.reserve(value.limbs().size());
    int64_t borrow = 0;
    for (size_t i = 0; i < value.limbs().size(); ++i) {
        int64_t a = static_cast<int64_t>(value.limbs()[i]);
        int64_t b = (i < other.limbs().size()) ? static_cast<int64_t>(other.limbs()[i]) : 0LL;
        int64_t diff = a - b - borrow;
        if (diff < 0) {
            diff += 0x100000000LL;
            borrow = 1;
        } else {
            borrow = 0;
        }
        result_limbs.push_back(static_cast<uint32_t>(diff));
    }
    return BigInt::from_limbs(std::move(result_limbs));
}

BigInt operator*(const BigInt& value, const BigInt& other) {
    if (value.is_zero() || other.is_zero()) return BigInt();
    std::vector<uint32_t> result_limbs;
    size_t n = value.limbs().size();
    size_t m = other.limbs().size();
    result_limbs.resize(n + m, 0);

    for (size_t i = 0; i < n; ++i) {
        uint64_t carry = 0;
        for (size_t j = 0; j < m; ++j) {
            uint64_t cur = static_cast<uint64_t>(result_limbs[i + j]) +
                           static_cast<uint64_t>(value.limbs()[i]) * static_cast<uint64_t>(other.limbs()[j]) +
                           carry;
            result_limbs[i + j] = static_cast<uint32_t>(cur & 0xFFFFFFFFULL);
            carry = cur >> 32;
        }
        size_t k = i + m;
        while (carry > 0) {
            if (k >= result_limbs.size()) result_limbs.push_back(0);
            uint64_t cur = static_cast<uint64_t>(result_limbs[k]) + carry;
            result_limbs[k] = static_cast<uint32_t>(cur & 0xFFFFFFFFULL);
            carry = cur >> 32;
            k++;
        }
    }
    return BigInt::from_limbs(std::move(result_limbs));
}

BigInt operator<<(const BigInt& value, size_t shift) {
    if (value.is_zero() || shift == 0) return value;
    size_t limb_shift = shift / 32;
    size_t bit_shift = shift % 32;

    std::vector<uint32_t> result_limbs;
    result_limbs.resize(value.limbs().size() + limb_shift + 1, 0);

    if (bit_shift == 0) {
        for (size_t i = 0; i < value.limbs().size(); ++i) {
            result_limbs[i + limb_shift] = value.limbs()[i];
        }
    } else {
        uint32_t carry = 0;
        for (size_t i = 0; i < value.limbs().size(); ++i) {
            uint64_t cur = (static_cast<uint64_t>(value.limbs()[i]) << bit_shift) | carry;
            result_limbs[i + limb_shift] = static_cast<uint32_t>(cur & 0xFFFFFFFFULL);
            carry = static_cast<uint32_t>(cur >> 32);
        }
        if (carry > 0) {
            result_limbs[value.limbs().size() + limb_shift] = carry;
        }
    }
    return BigInt::from_limbs(std::move(result_limbs));
}

BigInt operator>>(const BigInt& value, size_t shift) {
    if (value.is_zero() || shift == 0) return value;
    size_t limb_shift = shift / 32;
    size_t bit_shift = shift % 32;

    if (limb_shift >= value.limbs().size()) return BigInt();

    std::vector<uint32_t> result_limbs;
    size_t new_size = value.limbs().size() - limb_shift;
    result_limbs.resize(new_size, 0);

    if (bit_shift == 0) {
        for (size_t i = 0; i < new_size; ++i) {
            result_limbs[i] = value.limbs()[i + limb_shift];
        }
    } else {
        for (size_t i = 0; i < new_size; ++i) {
            uint32_t cur = value.limbs()[i + limb_shift] >> bit_shift;
            if (i + 1 < new_size) {
                cur |= (value.limbs()[i + limb_shift + 1] << (32 - bit_shift));
            }
            result_limbs[i] = cur;
        }
    }
    return BigInt::from_limbs(std::move(result_limbs));
}

void BigInt::divmod(const BigInt& u_in, const BigInt& v_in, BigInt& q_out, BigInt& r_out) {
    BigInt quotient, remainder;
    if (v_in.is_zero()) {
        throw std::domain_error("divmod: chia cho 0");
    }
    if (u_in < v_in) {
        quotient = BigInt();
        remainder = u_in;
        q_out = std::move(quotient);
        r_out = std::move(remainder);
        return;
    }
    if (v_in.limbs_.size() == 1) {
        uint32_t v = v_in.limbs_[0];
        quotient.limbs_.resize(u_in.limbs_.size(), 0);
        uint64_t rem = 0;
        for (size_t i = u_in.limbs_.size(); i > 0; --i) {
            uint64_t cur = (rem << 32) | static_cast<uint64_t>(u_in.limbs_[i - 1]);
            quotient.limbs_[i - 1] = static_cast<uint32_t>(cur / v);
            rem = cur % v;
        }
        quotient = from_limbs(std::move(quotient.limbs_));
        remainder = BigInt(rem);
        q_out = std::move(quotient);
        r_out = std::move(remainder);
        return;
    }

    // Knuth Algorithm D cho phep chia nhieu chu so (v_in.limbs_.size() >= 2)
    size_t n = v_in.limbs_.size();
    size_t m = u_in.limbs_.size() - n;

    // D1: Chuan hoa (Normalize)
    uint32_t v_top = v_in.limbs_.back();
    size_t d = 0;
    while ((v_top & 0x80000000U) == 0) {
        d++;
        v_top <<= 1;
    }

    BigInt u = u_in << d;
    BigInt v = v_in << d;

    std::vector<uint32_t> un = u.limbs_;
    un.resize(m + n + 1, 0);

    const std::vector<uint32_t>& vn = v.limbs_;
    quotient.limbs_.assign(m + 1, 0);

    uint64_t vn_1 = vn[n - 1];
    uint64_t vn_2 = vn[n - 2];

    // Vong lap j tu m giam ve 0
    for (size_t step = m + 1; step > 0; --step) {
        const size_t j = step - 1;
        uint64_t u_top2 = (static_cast<uint64_t>(un[j + n]) << 32) | static_cast<uint64_t>(un[j + n - 1]);
        uint64_t qhat = u_top2 / vn_1;
        uint64_t rhat = u_top2 % vn_1;

        while (qhat >= 0x100000000ULL ||
               (qhat * vn_2 > ((rhat << 32) | static_cast<uint64_t>(un[j + n - 2])))) {
            qhat--;
            rhat += vn_1;
            if (rhat >= 0x100000000ULL) break;
        }

        // D4: Nhan va tru: un[j ... j+n] -= qhat * vn[0 ... n-1]
        uint64_t carry = 0;
        for (size_t i = 0; i < n; ++i) {
            uint64_t prod = qhat * static_cast<uint64_t>(vn[i]) + carry;
            carry = prod >> 32;
            uint64_t prod_lo = prod & 0xFFFFFFFFULL;
            if (static_cast<uint64_t>(un[j + i]) < prod_lo) {
                carry += 1;
            }
            un[j + i] -= static_cast<uint32_t>(prod_lo);
        }

        bool negative = (static_cast<uint64_t>(un[j + n]) < carry);
        un[j + n] -= static_cast<uint32_t>(carry);

        // D5 & D6: Kiem tra va Cong tra (Add back) neu bi am
        if (negative) {
            qhat--;
            uint64_t add_carry = 0;
            for (size_t i = 0; i < n; ++i) {
                uint64_t sum = static_cast<uint64_t>(un[j + i]) + static_cast<uint64_t>(vn[i]) + add_carry;
                un[j + i] = static_cast<uint32_t>(sum & 0xFFFFFFFFULL);
                add_carry = sum >> 32;
            }
            un[j + n] += static_cast<uint32_t>(add_carry);
        }

        quotient.limbs_[j] = static_cast<uint32_t>(qhat);
    }

    quotient = from_limbs(std::move(quotient.limbs_));

    // D8: Khoi phuc chuan hoa cho so du
    BigInt rem;
    rem.limbs_.assign(un.begin(), un.begin() + static_cast<std::ptrdiff_t>(n));
    rem = from_limbs(std::move(rem.limbs_));
    remainder = rem >> d;
    q_out = std::move(quotient);
    r_out = std::move(remainder);
}

BigInt operator/(const BigInt& a, const BigInt& b) {
    BigInt q, r;
    BigInt::divmod(a, b, q, r);
    return q;
}

BigInt operator%(const BigInt& a, const BigInt& b) {
    BigInt q, r;
    BigInt::divmod(a, b, q, r);
    return r;
}

std::ostream& operator<<(std::ostream& out, const BigInt& value) {
    return out << value.to_decimal();
}

BigInt modular_exponentiation(const BigInt& base, const BigInt& exponent, const BigInt& mod) {
    if (mod.is_zero()) throw std::domain_error("modular_exponentiation: mo-dun bang 0");
    if (mod == BigInt(1)) return BigInt();
    BigInt result(1);
    BigInt factor = base % mod;
    // Right-to-left binary: at most two modular multiplications per exponent bit.
    for (size_t i = 0; i < exponent.bit_length(); ++i) {
        if (exponent.bit(i)) result = (result * factor) % mod;
        factor = (factor * factor) % mod;
    }
    return result;
}
