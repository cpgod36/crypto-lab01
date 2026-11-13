// Sinh so ngau nhien tren nen PRNG SHAKE128 cua giang vien (lib/fips202/prng.h).
#include "random.h"

#include <stdexcept>
#include <vector>

void random_init(prng_ctx* ctx) {
    uint8_t seed[32];
    randombytes(seed, static_cast<uint8_t>(sizeof(seed)));
    prng_seed(ctx, seed, sizeof(seed));
    // Xoa seed khoi bo nho sau khi dung. Ghi qua con tro volatile de trinh bien dich
    // khong bo vong lap nay khi toi uu (memset tren bien sap het pham vi co the bi loai bo).
    volatile uint8_t* wipe = seed;
    for (size_t i = 0; i < sizeof(seed); ++i) {
        wipe[i] = 0;
    }
}

void random_init_fixed(prng_ctx* ctx, const uint8_t* seed, size_t length) {
    prng_seed(ctx, seed, length);
}

BigInt random_bits(prng_ctx* ctx, size_t bits) {
    if (bits == 0) {
        return BigInt();
    }
    const size_t limb_count = (bits + 31) / 32;
    std::vector<uint32_t> limbs(limb_count);
    for (size_t i = 0; i < limb_count; ++i) {
        limbs[i] = prng_next_u32(ctx);
    }
    const size_t extra = bits % 32;
    if (extra != 0) {
        limbs.back() &= (static_cast<uint32_t>(1) << extra) - 1;
    }
    return BigInt::from_limbs(limbs);
}

BigInt random_range(prng_ctx* ctx, const BigInt& low, const BigInt& high) {
    if (low > high) {
        throw std::invalid_argument("random_range: low > high");
    }
    const BigInt span = high - low;
    if (span.is_zero()) {
        return low;
    }
    const size_t bits = span.bit_length();
    while (true) {
        BigInt candidate = random_bits(ctx, bits);
        if (candidate <= span) {
            return low + candidate;
        }
    }
}