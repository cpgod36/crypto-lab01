// Chuong trinh trung gian cho kiem thu doi chieu (tests/diff_test.py).
// Moi dong vao: "<phep_toan> <tham so>..."; moi dong ra: ket qua, hoac "LOI <thong bao>" neu ham nem ngoai le.
// So lon vao/ra o dang hex; seed o dang hex.
#include <cstdint>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

#include "bigint.h"
#include "dh.h"
#include "prime.h"
#include "random.h"

namespace {

std::vector<uint8_t> hex_bytes(const std::string& text) {
    std::vector<uint8_t> out;
    for (size_t i = 0; i + 1 < text.size(); i += 2) {
        out.push_back(static_cast<uint8_t>(std::stoul(text.substr(i, 2), nullptr, 16)));
    }
    return out;
}

prng_ctx seeded(const std::string& seed_hex) {
    const std::vector<uint8_t> seed = hex_bytes(seed_hex);
    prng_ctx ctx;
    random_init_fixed(&ctx, seed.data(), seed.size());
    return ctx;
}

std::string join(const std::vector<std::string>& parts) {
    std::string out;
    for (size_t i = 0; i < parts.size(); ++i) out += (i ? "," : "") + parts[i];
    return out;
}

BigInt read_hex(std::istream& in) {
    std::string token;
    in >> token;
    return BigInt::from_hex(token);
}

std::string run(const std::string& op, std::istream& in) {
    // ---- So lon (Long) ----
    if (op == "fromdec") {
        std::string token;
        in >> token;
        return BigInt::from_decimal(token).to_hex();
    }
    if (op == "dec") return read_hex(in).to_decimal();
    if (op == "shl" || op == "shr") {
        const BigInt a = read_hex(in);
        size_t shift = 0;
        in >> shift;
        return (op == "shl" ? a << shift : a >> shift).to_hex();
    }
    if (op == "modsmall") {
        const BigInt a = read_hex(in);
        std::string token;
        in >> token;
        std::ostringstream out;
        out << std::hex << a.mod_small(static_cast<uint32_t>(std::stoul(token, nullptr, 16)));
        return out.str();
    }
    if (op == "bitlen") return std::to_string(read_hex(in).bit_length());
    if (op == "pow") {
        const BigInt base = read_hex(in), exponent = read_hex(in), mod = read_hex(in);
        return modular_exponentiation(base, exponent, mod).to_hex();
    }
    if (op == "add" || op == "sub" || op == "mul" || op == "div" || op == "mod" || op == "cmp") {
        const BigInt a = read_hex(in), b = read_hex(in);
        if (op == "add") return (a + b).to_hex();
        if (op == "sub") return (a - b).to_hex();
        if (op == "mul") return (a * b).to_hex();
        if (op == "div") return (a / b).to_hex();
        if (op == "mod") return (a % b).to_hex();
        return std::to_string(BigInt::compare(a, b));
    }

    // ---- Ngau nhien va nguyen to (Viet) ----
    std::string seed;
    in >> seed;
    if (op == "u64") {
        // Kiem tra random_init_fixed hap thu dung seed: dau ra phai la luong SHAKE128(seed).
        prng_ctx ctx = seeded(seed);
        int count = 0;
        in >> count;
        std::vector<std::string> parts;
        for (int i = 0; i < count; ++i) {
            std::ostringstream out;
            out << std::hex << prng_next_u64(&ctx);
            parts.push_back(out.str());
        }
        return join(parts);
    }
    if (op == "bits") {
        prng_ctx ctx = seeded(seed);
        size_t bits = 0;
        int count = 0;
        in >> bits >> count;
        std::vector<std::string> parts;
        for (int i = 0; i < count; ++i) parts.push_back(random_bits(&ctx, bits).to_hex());
        return join(parts);
    }
    if (op == "range") {
        prng_ctx ctx = seeded(seed);
        const BigInt low = read_hex(in), high = read_hex(in);
        int count = 0;
        in >> count;
        std::vector<std::string> parts;
        for (int i = 0; i < count; ++i) parts.push_back(random_range(&ctx, low, high).to_hex());
        return join(parts);
    }
    if (op == "prime") {
        prng_ctx ctx = seeded(seed);
        return is_probable_prime(&ctx, read_hex(in), 40) ? "1" : "0";
    }
    if (op == "safeprime") {
        prng_ctx ctx = seeded(seed);
        size_t bits = 0;
        in >> bits;
        return generate_safe_prime(&ctx, bits, 40).to_hex();
    }

    // ---- Diffie-Hellman (Cao) ----
    if (op == "privkey") {
        prng_ctx ctx = seeded(seed);
        const BigInt p = read_hex(in);
        int count = 0;
        in >> count;
        std::vector<std::string> parts;
        for (int i = 0; i < count; ++i) parts.push_back(generate_private_key(&ctx, p).to_hex());
        return join(parts);
    }
    if (op == "generator") {
        prng_ctx ctx = seeded(seed);
        return generate_generator(&ctx, read_hex(in)).to_hex();
    }
    if (op == "valid") {
        // Khong dung seed; tham so dau tien chinh la gia tri can kiem tra.
        const BigInt value = BigInt::from_hex(seed);
        return is_valid_public_value(value, read_hex(in)) ? "1" : "0";
    }
    throw std::invalid_argument("phep toan khong ton tai: " + op);
}

}  // namespace

int main() {
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream in(line);
        std::string op;
        in >> op;
        try {
            std::cout << run(op, in) << "\n";
        } catch (const std::exception& error) {
            std::cout << "LOI " << error.what() << "\n";
        }
    }
    return 0;
}
