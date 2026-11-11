// Phu trach: Cao.
// Cac thanh phan cua trao doi khoa Diffie-Hellman tren nhom con bac q cua Z_p*, voi p = 2q + 1.
#ifndef LAB01_DH_H
#define LAB01_DH_H

#include "bigint.h"
#include "lib/fips202/prng.h"

// Phan tu sinh g cua nhom con bac q (g != 1 va g^q mod p = 1).
BigInt generate_generator(prng_ctx* ctx, const BigInt& p);

// Khoa rieng ngau nhien phan phoi deu trong [2, p - 2].
BigInt generate_private_key(prng_ctx* ctx, const BigInt& p);

// Gia tri cong khai nhan duoc hop le khi nam trong [2, p - 2] va thuoc nhom con bac q.
bool is_valid_public_value(const BigInt& value, const BigInt& p);

#endif
