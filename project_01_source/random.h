// Phu trach: Viet.
// Sinh so ngau nhien tren nen thu vien PRNG SHAKE128 cua giang vien (lib/fips202/prng.h).
#ifndef LAB01_RANDOM_H
#define LAB01_RANDOM_H

#include <cstddef>
#include <cstdint>

#include "bigint.h"
#include "lib/fips202/prng.h"

// Seed ctx bang 32 byte lay tu randombytes() (getrandom cua he dieu hanh).
void random_init(prng_ctx* ctx);

// Seed ctx bang dung `length` byte cua `seed`, de ket qua lap lai duoc khi kiem thu.
void random_init_fixed(prng_ctx* ctx, const uint8_t* seed, size_t length);

// So ngau nhien phan phoi deu trong [0, 2^bits).
BigInt random_bits(prng_ctx* ctx, size_t bits);

// So ngau nhien phan phoi deu trong [low, high], gom ca hai dau.
// Nem std::invalid_argument neu low > high.
BigInt random_range(prng_ctx* ctx, const BigInt& low, const BigInt& high);

#endif
