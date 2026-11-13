// Phu trach: Cao.
// Diffie-Hellman tren nhom con bac q cua Z_p*, voi p = 2q + 1 la so nguyen to an toan.
#include "dh.h"

#include <stdexcept>

#include "random.h"

namespace {

// So lan thu toi da khi tim phan tu sinh. Voi p la so nguyen to an toan, lan thu dau tien
// luon thanh cong (xem generate_generator); vuot qua so lan nay nghia la p sai.
const int MAX_GENERATOR_ATTEMPTS = 64;

// Ca ba ham deu can khoang [2, p - 2] khac rong va q = (p - 1) / 2 nguyen, tuc p le va p >= 5.
void require_valid_modulus(const BigInt& p) {
    if (p < BigInt(5) || !p.is_odd()) {
        throw std::invalid_argument("dh: p phai le va p >= 5 (so nguyen to an toan)");
    }
}

}  // namespace

// Z_p* co bac p - 1 = 2q nen chi co cac nhom con bac 1, 2, q, 2q.
// Voi h trong [2, p - 2] (tuc h khac 1 va p - 1):
//   - (h^2)^q = h^(p-1) = 1 theo dinh ly Fermat nho, nen bac cua h^2 chia het q;
//   - h^2 != 1 vi x^2 = 1 (mod p) chi co hai nghiem 1 va p - 1.
// Vi q nguyen to, h^2 co bac dung bang q. Dung g bac q (thay vi phan tu bac 2q nhu g = 2 voi
// mot so p) thi g^a khong lam lo bit thap nhat cua khoa rieng a qua ky hieu Legendre.
BigInt generate_generator(prng_ctx* ctx, const BigInt& p) {
    require_valid_modulus(p);
    const BigInt one(1);
    const BigInt q = (p - one) >> 1;
    for (int attempt = 0; attempt < MAX_GENERATOR_ATTEMPTS; ++attempt) {
        const BigInt h = random_range(ctx, BigInt(2), p - BigInt(2));
        const BigInt g = modular_exponentiation(h, BigInt(2), p);
        // Kiem tra lai thay vi chi tin vao ly thuyet, de phat hien p khong phai so nguyen to an toan.
        if (g != one && modular_exponentiation(g, q, p) == one) return g;
    }
    throw std::invalid_argument("generate_generator: khong tim duoc phan tu sinh, p khong phai so nguyen to an toan");
}

// Theo de bai, khoa rieng la so ngau nhien phan phoi deu trong [2, p - 2].
BigInt generate_private_key(prng_ctx* ctx, const BigInt& p) {
    require_valid_modulus(p);
    return random_range(ctx, BigInt(2), p - BigInt(2));
}

// Tu choi 0, 1, p - 1 (va moi gia tri ngoai [2, p - 2]) cung moi phan tu ngoai nhom con bac q.
// Neu chap nhan cac gia tri nay, ben gui gia tri xau co the ep bi mat chung ve nhom con nho
// {1} hoac {1, p - 1}, de doan duoc bi mat.
bool is_valid_public_value(const BigInt& value, const BigInt& p) {
    require_valid_modulus(p);
    if (value < BigInt(2) || value > p - BigInt(2)) return false;
    const BigInt q = (p - BigInt(1)) >> 1;
    return modular_exponentiation(value, q, p) == BigInt(1);
}
