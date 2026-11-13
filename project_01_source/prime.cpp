// Kiem tra nguyen to (chia thu + Miller-Rabin) va sinh so nguyen to an toan.
#include "prime.h"

#include <stdexcept>
#include <vector>

#include "random.h"

namespace {

const uint32_t kSieveLimit = 10000;

const size_t kExactBits = 32;

// Bang cac so nguyen to <= kSieveLimit (sang Eratosthenes, tao mot lan).
const std::vector<uint32_t>& small_primes() {
    static const std::vector<uint32_t> primes = [] {
        std::vector<bool> composite(kSieveLimit + 1, false);
        std::vector<uint32_t> result;
        for (uint32_t i = 2; i <= kSieveLimit; ++i) {
            if (composite[i]) {
                continue;
            }
            result.push_back(i);
            for (uint32_t j = i * i; j <= kSieveLimit; j += i) {
                composite[j] = true;
            }
        }
        return result;
    }();
    return primes;
}

bool is_prime_small(uint64_t n) {
    if (n < 2) {
        return false;
    }
    if (n % 2 == 0) {
        return n == 2;
    }
    for (uint64_t d = 3; d * d <= n; d += 2) {
        if (n % d == 0) {
            return false;
        }
    }
    return true;
}

bool miller_rabin(prng_ctx* ctx, const BigInt& n, int rounds) {
    const BigInt one(1);
    const BigInt two(2);
    const BigInt n_minus_1 = n - one;

    size_t s = 0;
    while (!n_minus_1.bit(s)) {
        ++s;
    }
    const BigInt d = n_minus_1 >> s;
    const BigInt upper = n - two;

    for (int round = 0; round < rounds; ++round) {
        const BigInt a = random_range(ctx, two, upper);
        BigInt x = modular_exponentiation(a, d, n);
        if (x == one || x == n_minus_1) {
            continue;
        }
        bool witness_of_composite = true;
        for (size_t r = 1; r < s; ++r) {
            x = (x * x) % n;
            if (x == n_minus_1) {
                witness_of_composite = false;
                break;
            }
            if (x == one) {
                break;
            }
        }
        if (witness_of_composite) {
            return false;
        }
    }
    return true;
}

bool is_safe_prime_pair(prng_ctx* ctx, const BigInt& q, const BigInt& p, int rounds) {
    return is_probable_prime(ctx, q, rounds) && is_probable_prime(ctx, p, rounds);
}

}  // namespace

bool is_probable_prime(prng_ctx* ctx, const BigInt& n, int rounds) {
    // Voi rounds < 1, Miller-Rabin khong chay vong nao va moi hop so qua duoc chia thu se bi coi la nguyen to.
    if (rounds < 1) {
        throw std::invalid_argument("is_probable_prime: rounds phai >= 1");
    }
    if (n.bit_length() <= kExactBits) {
        const uint64_t value = n.is_zero() ? 0 : n.limbs()[0];
        return is_prime_small(value);
    }

    if (!n.is_odd()) {
        return false;
    }
    for (uint32_t r : small_primes()) {
        if (r == 2) {
            continue;
        }
        if (n.mod_small(r) == 0) {
            return false;
        }
    }
    return miller_rabin(ctx, n, rounds);
}

BigInt generate_safe_prime(prng_ctx* ctx, size_t bitsize, int rounds) {
    if (bitsize < 3) {
        throw std::invalid_argument("generate_safe_prime: bitsize qua nho (can >= 3)");
    }
    if (rounds < 1) {
        throw std::invalid_argument("generate_safe_prime: rounds phai >= 1");
    }

    const size_t q_bits = bitsize - 1;
    const BigInt one(1);
    const BigInt top_bit = one << (q_bits - 1);

    const bool use_sieve = q_bits > kExactBits;
    const std::vector<uint32_t>& primes = small_primes();

    while (true) {
        const BigInt q = top_bit + (random_bits(ctx, q_bits - 2) << 1) + one;
        const BigInt p = (q << 1) + one;

        if (!use_sieve) {
            if (is_safe_prime_pair(ctx, q, p, rounds)) {
                return p;
            }
            continue;
        }

        bool survives = true;
        for (uint32_t r : primes) {
            if (r == 2) {
                continue;
            }
            const uint64_t rq = q.mod_small(r);
            if (rq == 0 || (2 * rq + 1) % r == 0) {
                survives = false;
                break;
            }
        }
        if (!survives) {
            continue;
        }

        if (miller_rabin(ctx, q, 1) && miller_rabin(ctx, p, 1) &&
            miller_rabin(ctx, q, rounds) && miller_rabin(ctx, p, rounds)) {
            return p;
        }
    }
}