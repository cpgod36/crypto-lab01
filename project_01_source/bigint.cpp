#ifndef PROJECT_01_BIGINT_CPP
#define PROJECT_01_BIGINT_CPP

#include <cstdint>
#include <cstddef>
#include <vector>
#include <string>
#include <iostream>
#include <stdexcept>
#include <algorithm>
#include <iomanip>
#include <sstream>

class BigInt {
public:
    std::vector<uint32_t> limbs; // Little-endian: limbs[0] la limb thap nhat

    void trim() {
        while (!limbs.empty() && limbs.back() == 0) {
            limbs.pop_back();
        }
    }

    BigInt() {}

    BigInt(uint64_t value) {
        if (value > 0) {
            limbs.push_back(static_cast<uint32_t>(value & 0xFFFFFFFFULL));
            uint32_t high = static_cast<uint32_t>(value >> 32);
            if (high > 0) {
                limbs.push_back(high);
            }
        }
    }

    bool is_zero() const {
        return limbs.empty();
    }

    bool is_odd() const {
        return !limbs.empty() && ((limbs[0] & 1U) != 0);
    }

    size_t bit_length() const {
        if (limbs.empty()) return 0;
        size_t bits = (limbs.size() - 1) * 32;
        uint32_t top = limbs.back();
        int top_bits = 0;
        while (top > 0) {
            top_bits++;
            top >>= 1;
        }
        return bits + static_cast<size_t>(top_bits);
    }

    bool bit(size_t index) const {
        size_t limb_idx = index / 32;
        if (limb_idx >= limbs.size()) return false;
        size_t bit_idx = index % 32;
        return ((limbs[limb_idx] >> bit_idx) & 1U) != 0;
    }

    static int compare(const BigInt& a, const BigInt& b) {
        if (a.limbs.size() < b.limbs.size()) return -1;
        if (a.limbs.size() > b.limbs.size()) return 1;
        for (size_t i = a.limbs.size(); i > 0; --i) {
            if (a.limbs[i - 1] < b.limbs[i - 1]) return -1;
            if (a.limbs[i - 1] > b.limbs[i - 1]) return 1;
        }
        return 0;
    }

    bool operator==(const BigInt& o) const { return compare(*this, o) == 0; }
    bool operator!=(const BigInt& o) const { return compare(*this, o) != 0; }
    bool operator<(const BigInt& o) const { return compare(*this, o) < 0; }
    bool operator<=(const BigInt& o) const { return compare(*this, o) <= 0; }
    bool operator>(const BigInt& o) const { return compare(*this, o) > 0; }
    bool operator>=(const BigInt& o) const { return compare(*this, o) >= 0; }

    static BigInt from_hex(const std::string& hex_str) {
        BigInt res;
        size_t start = 0;
        while (start < hex_str.size() && (hex_str[start] == ' ' || hex_str[start] == '\t' || hex_str[start] == '\n' || hex_str[start] == '\r')) {
            start++;
        }
        if (start + 1 < hex_str.size() && hex_str[start] == '0' && (hex_str[start + 1] == 'x' || hex_str[start + 1] == 'X')) {
            start += 2;
        }
        while (start < hex_str.size() && hex_str[start] == '0') {
            start++;
        }
        if (start >= hex_str.size()) {
            return res;
        }

        size_t len = hex_str.size() - start;
        size_t num_limbs = (len + 7) / 8;
        res.limbs.resize(num_limbs, 0);

        for (size_t i = 0; i < len; ++i) {
            char c = hex_str[hex_str.size() - 1 - i];
            uint32_t val = 0;
            if (c >= '0' && c <= '9') val = static_cast<uint32_t>(c - '0');
            else if (c >= 'a' && c <= 'f') val = static_cast<uint32_t>(c - 'a' + 10);
            else if (c >= 'A' && c <= 'F') val = static_cast<uint32_t>(c - 'A' + 10);
            else continue;

            size_t limb_idx = i / 8;
            size_t shift = (i % 8) * 4;
            res.limbs[limb_idx] |= (val << shift);
        }
        res.trim();
        return res;
    }

    std::string to_hex() const {
        if (is_zero()) return "0";
        static const char hex_chars[] = "0123456789abcdef";
        std::string res;

        uint32_t top = limbs.back();
        std::string top_str;
        while (top > 0) {
            top_str += hex_chars[top & 0xFU];
            top >>= 4;
        }
        std::reverse(top_str.begin(), top_str.end());
        res += top_str;

        for (size_t i = limbs.size() - 1; i > 0; --i) {
            uint32_t val = limbs[i - 1];
            for (int b = 28; b >= 0; b -= 4) {
                res += hex_chars[(val >> b) & 0xFU];
            }
        }
        return res;
    }

    BigInt operator+(const BigInt& other) const {
        BigInt res;
        size_t n = std::max(limbs.size(), other.limbs.size());
        res.limbs.reserve(n + 1);
        uint64_t carry = 0;
        for (size_t i = 0; i < n || carry > 0; ++i) {
            uint64_t a = (i < limbs.size()) ? static_cast<uint64_t>(limbs[i]) : 0ULL;
            uint64_t b = (i < other.limbs.size()) ? static_cast<uint64_t>(other.limbs[i]) : 0ULL;
            uint64_t sum = a + b + carry;
            res.limbs.push_back(static_cast<uint32_t>(sum & 0xFFFFFFFFULL));
            carry = sum >> 32;
        }
        res.trim();
        return res;
    }

    BigInt operator-(const BigInt& other) const {
        if (*this < other) {
            throw std::invalid_argument(u8"Ket qua phep tru am");
        }
        BigInt res;
        res.limbs.reserve(limbs.size());
        int64_t borrow = 0;
        for (size_t i = 0; i < limbs.size(); ++i) {
            int64_t a = static_cast<int64_t>(limbs[i]);
            int64_t b = (i < other.limbs.size()) ? static_cast<int64_t>(other.limbs[i]) : 0LL;
            int64_t diff = a - b - borrow;
            if (diff < 0) {
                diff += 0x100000000LL;
                borrow = 1;
            } else {
                borrow = 0;
            }
            res.limbs.push_back(static_cast<uint32_t>(diff));
        }
        res.trim();
        return res;
    }

    BigInt operator<<(size_t shift) const {
        if (is_zero() || shift == 0) return *this;
        size_t limb_shift = shift / 32;
        size_t bit_shift = shift % 32;

        BigInt res;
        res.limbs.resize(limbs.size() + limb_shift + 1, 0);

        if (bit_shift == 0) {
            for (size_t i = 0; i < limbs.size(); ++i) {
                res.limbs[i + limb_shift] = limbs[i];
            }
        } else {
            uint32_t carry = 0;
            for (size_t i = 0; i < limbs.size(); ++i) {
                uint64_t cur = (static_cast<uint64_t>(limbs[i]) << bit_shift) | carry;
                res.limbs[i + limb_shift] = static_cast<uint32_t>(cur & 0xFFFFFFFFULL);
                carry = static_cast<uint32_t>(cur >> 32);
            }
            if (carry > 0) {
                res.limbs[limbs.size() + limb_shift] = carry;
            }
        }
        res.trim();
        return res;
    }

    BigInt operator>>(size_t shift) const {
        if (is_zero() || shift == 0) return *this;
        size_t limb_shift = shift / 32;
        size_t bit_shift = shift % 32;

        if (limb_shift >= limbs.size()) return BigInt();

        BigInt res;
        size_t new_size = limbs.size() - limb_shift;
        res.limbs.resize(new_size, 0);

        if (bit_shift == 0) {
            for (size_t i = 0; i < new_size; ++i) {
                res.limbs[i] = limbs[i + limb_shift];
            }
        } else {
            for (size_t i = 0; i < new_size; ++i) {
                uint32_t cur = limbs[i + limb_shift] >> bit_shift;
                if (i + 1 < new_size) {
                    cur |= (limbs[i + limb_shift + 1] << (32 - bit_shift));
                }
                res.limbs[i] = cur;
            }
        }
        res.trim();
        return res;
    }

    BigInt operator*(const BigInt& other) const {
        if (is_zero() || other.is_zero()) return BigInt();
        BigInt res;
        size_t n = limbs.size();
        size_t m = other.limbs.size();
        res.limbs.resize(n + m, 0);

        for (size_t i = 0; i < n; ++i) {
            uint64_t carry = 0;
            for (size_t j = 0; j < m; ++j) {
                uint64_t cur = static_cast<uint64_t>(res.limbs[i + j]) +
                               static_cast<uint64_t>(limbs[i]) * static_cast<uint64_t>(other.limbs[j]) +
                               carry;
                res.limbs[i + j] = static_cast<uint32_t>(cur & 0xFFFFFFFFULL);
                carry = cur >> 32;
            }
            size_t k = i + m;
            while (carry > 0) {
                if (k >= res.limbs.size()) res.limbs.push_back(0);
                uint64_t cur = static_cast<uint64_t>(res.limbs[k]) + carry;
                res.limbs[k] = static_cast<uint32_t>(cur & 0xFFFFFFFFULL);
                carry = cur >> 32;
                k++;
            }
        }
        res.trim();
        return res;
    }

    uint32_t mod_small(uint32_t divisor) const {
        if (divisor == 0) throw std::invalid_argument(u8"Chia cho 0 trong mod_small");
        if (is_zero()) return 0;
        uint64_t rem = 0;
        for (size_t i = limbs.size(); i > 0; --i) {
            rem = ((rem << 32) | static_cast<uint64_t>(limbs[i - 1])) % divisor;
        }
        return static_cast<uint32_t>(rem);
    }

    static void divmod(const BigInt& u_in, const BigInt& v_in, BigInt& q_out, BigInt& r_out) {
        if (v_in.is_zero()) {
            throw std::invalid_argument(u8"Phep chia cho 0");
        }
        if (u_in < v_in) {
            q_out = BigInt();
            r_out = u_in;
            return;
        }
        if (v_in.limbs.size() == 1) {
            uint32_t v = v_in.limbs[0];
            q_out.limbs.resize(u_in.limbs.size(), 0);
            uint64_t rem = 0;
            for (size_t i = u_in.limbs.size(); i > 0; --i) {
                uint64_t cur = (rem << 32) | static_cast<uint64_t>(u_in.limbs[i - 1]);
                q_out.limbs[i - 1] = static_cast<uint32_t>(cur / v);
                rem = cur % v;
            }
            q_out.trim();
            r_out = BigInt(rem);
            return;
        }

        // Knuth Algorithm D cho phep chia nhieu chu so (v_in.limbs.size() >= 2)
        size_t n = v_in.limbs.size();
        size_t m = u_in.limbs.size() - n;

        // D1: Chuan hoa (Normalize)
        uint32_t v_top = v_in.limbs.back();
        size_t d = 0;
        while ((v_top & 0x80000000U) == 0) {
            d++;
            v_top <<= 1;
        }

        BigInt u = u_in << d;
        BigInt v = v_in << d;

        std::vector<uint32_t> un = u.limbs;
        while (un.size() <= u_in.limbs.size() + (d > 0 ? 1 : 0)) {
            un.push_back(0);
        }
        while (un.size() < m + n + 1) {
            un.push_back(0);
        }

        const std::vector<uint32_t>& vn = v.limbs;
        q_out.limbs.assign(m + 1, 0);

        uint64_t vn_1 = vn[n - 1];
        uint64_t vn_2 = vn[n - 2];

        // Vong lap j tu m giam ve 0
        for (int j = static_cast<int>(m); j >= 0; --j) {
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

            q_out.limbs[j] = static_cast<uint32_t>(qhat);
        }

        q_out.trim();

        // D8: Khoi phuc chuan hoa cho so du
        BigInt rem;
        rem.limbs.assign(un.begin(), un.begin() + n);
        rem.trim();
        r_out = rem >> d;
    }

    BigInt operator/(const BigInt& other) const {
        BigInt q, r;
        divmod(*this, other, q, r);
        return q;
    }

    BigInt operator%(const BigInt& other) const {
        BigInt q, r;
        divmod(*this, other, q, r);
        return r;
    }

    static BigInt from_decimal(const std::string& dec_str) {
        BigInt res;
        size_t start = 0;
        while (start < dec_str.size() && (dec_str[start] == ' ' || dec_str[start] == '\t' || dec_str[start] == '\n' || dec_str[start] == '\r')) {
            start++;
        }
        while (start < dec_str.size() && dec_str[start] == '0') {
            start++;
        }
        if (start >= dec_str.size()) {
            return res;
        }

        BigInt base_1e9(1000000000ULL);
        size_t cur = start;
        size_t total_len = dec_str.size() - start;
        size_t rem_len = total_len % 9;

        if (rem_len > 0) {
            uint64_t val = 0;
            for (size_t i = 0; i < rem_len; ++i) {
                char c = dec_str[cur++];
                if (c >= '0' && c <= '9') {
                    val = val * 10 + (c - '0');
                }
            }
            res = BigInt(val);
        }

        while (cur < dec_str.size()) {
            uint64_t val = 0;
            for (size_t i = 0; i < 9 && cur < dec_str.size(); ++i) {
                char c = dec_str[cur++];
                if (c >= '0' && c <= '9') {
                    val = val * 10 + (c - '0');
                }
            }
            res = res * base_1e9 + BigInt(val);
        }

        return res;
    }

    std::string to_decimal() const {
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
};

inline BigInt modular_exponentiation_binary(BigInt base, BigInt exponent, const BigInt& mod) {
    if (mod == BigInt(1)) return BigInt(0);
    if (mod.is_zero()) throw std::invalid_argument(u8"Modulo bang 0 trong modular_exponentiation_binary");
    BigInt result(1);
    base = base % mod;
    while (!exponent.is_zero()) {
        if (exponent.is_odd()) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exponent = exponent >> 1;
    }
    return result;
}

inline BigInt modular_exponentiation(const BigInt& base, const BigInt& exponent, const BigInt& mod) {
    return modular_exponentiation_binary(base, exponent, mod);
}

#endif // PROJECT_01_BIGINT_CPP

