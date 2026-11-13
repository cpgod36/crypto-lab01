// Phu trach: Viet.
// Kiem tra nguyen to va sinh so nguyen to an toan.
#ifndef LAB01_PRIME_H
#define LAB01_PRIME_H

#include <cstddef>

#include "bigint.h"
#include "lib/fips202/prng.h"

// Kiem tra nguyen to xac suat (chia thu cho so nho, roi Miller-Rabin `rounds` vong voi co so ngau nhien).
// Xac suat nhan nham hop so khong qua 4^-rounds. Nem std::invalid_argument neu rounds < 1.
bool is_probable_prime(prng_ctx* ctx, const BigInt& n, int rounds = 40);

// Sinh p dung `bitsize` bit sao cho p va (p - 1) / 2 deu nguyen to.
// Nem std::invalid_argument neu bitsize qua nho de sinh duoc hoac rounds < 1.
BigInt generate_safe_prime(prng_ctx* ctx, size_t bitsize = 512, int rounds = 40);

#endif
