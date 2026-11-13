// Du lieu tong hop co dinh, chi dung de do hieu nang, khong sinh khoa.
#include "bigint.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <utility>
#include <vector>

namespace {
volatile uint32_t sink = 0;
uint32_t state = 0x24120088;
BigInt operand(size_t bits) {
    std::vector<uint32_t> limbs(bits / 32);
    for (auto& limb : limbs) {
        state = state * 1664525U + 1013904223U;
        limb = state;
    }
    limbs.back() |= 0x80000000U;
    return BigInt::from_limbs(std::move(limbs));
}
template<class Function> double measure(size_t count, Function function) {
    for (size_t i = 0; i < 128; ++i) function(i);
    const auto start = std::chrono::steady_clock::now();
    for (size_t i = 0; i < count; ++i) function(i);
    return std::chrono::duration<double, std::nano>(std::chrono::steady_clock::now() - start).count() / count;
}
void consume(const BigInt& value) { sink ^= value.is_zero() ? 0 : value.limbs()[0]; }
}

int main() {
    std::cout << "bits,mul_ns,div_ns,mod_ns,pow_ms\n" << std::fixed << std::setprecision(2);
    for (size_t bits : {512, 1024, 2048}) {
        std::vector<BigInt> a, b, wide, e;
        for (size_t i = 0; i < 128; ++i) {
            a.push_back(operand(bits)); b.push_back(operand(bits));
            wide.push_back(operand(2 * bits)); e.push_back(operand(bits));
        }
        const double mul = measure(20000, [&](size_t i) { consume(a[i % 128] * b[i % 128]); });
        const double div = measure(20000, [&](size_t i) { consume(wide[i % 128] / b[i % 128]); });
        const double mod = measure(20000, [&](size_t i) { consume(wide[i % 128] % b[i % 128]); });
        const double pow = measure(100, [&](size_t i) { consume(modular_exponentiation(a[i % 128], e[i % 128], b[i % 128])); });
        std::cout << bits << ',' << mul << ',' << div << ',' << mod << ',' << pow / 1e6 << '\n';
    }
}
