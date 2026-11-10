// Phu trach: Cao.
// Chuong trinh chinh: Alice va Bob trao doi khoa Diffie-Hellman va xac minh bi mat chung.
//
// Bien dich: make            Chay: ./dh [--bits N] [--rounds R] [--hex] [--show-private] [--seed HEX]
#include <chrono>
#include <cstdint>
#include <cstdlib>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "bigint.h"
#include "dh.h"
#include "prime.h"
#include "random.h"

namespace {

struct Options {
    size_t bits = 512;        // so bit cua p, toi thieu 512 theo de bai
    int rounds = 40;          // so vong Miller-Rabin
    bool hex = false;         // in so dang hex thay vi thap phan
    bool show_private = false;
    std::string seed_hex;     // rong: lay seed tu he dieu hanh
};

void print_usage(const char* program) {
    std::cout << "Cách dùng: " << program << " [tùy chọn]\n"
              << "  --bits N         Số bit của p, N >= 512 (mặc định 512)\n"
              << "  --rounds R       Số vòng Miller-Rabin, 1 <= R <= 256 (mặc định 40)\n"
              << "  --hex            In số ở dạng hex\n"
              << "  --show-private   In cả khóa riêng a, b (chỉ để kiểm tra)\n"
              << "  --seed HEX       Seed cố định tối đa 32 byte, để chạy lặp lại được khi kiểm thử\n"
              << "  --help           In hướng dẫn này\n";
}

bool parse_number(const std::string& text, long long low, long long high, long long& out) {
    if (text.empty() || text.size() > 9) return false;
    for (char c : text) {
        if (c < '0' || c > '9') return false;
    }
    out = std::atoll(text.c_str());
    return out >= low && out <= high;
}

bool parse_seed(const std::string& text, std::vector<uint8_t>& out) {
    if (text.empty() || text.size() % 2 != 0 || text.size() > 64) return false;
    out.clear();
    for (size_t i = 0; i < text.size(); i += 2) {
        const std::string byte = text.substr(i, 2);
        if (byte.find_first_not_of("0123456789abcdefABCDEF") != std::string::npos) return false;
        out.push_back(static_cast<uint8_t>(std::stoul(byte, nullptr, 16)));
    }
    return true;
}

std::string show(const BigInt& value, bool hex) {
    return hex ? "0x" + value.to_hex() : value.to_decimal();
}

}  // namespace

int main(int argc, char** argv) {
    Options opt;
    for (int i = 1; i < argc; ++i) {
        const std::string arg = argv[i];
        const bool has_value = i + 1 < argc;
        long long number = 0;
        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        } else if (arg == "--bits" && has_value && parse_number(argv[i + 1], 512, 16384, number)) {
            opt.bits = static_cast<size_t>(number);
            ++i;
        } else if (arg == "--rounds" && has_value && parse_number(argv[i + 1], 1, 256, number)) {
            opt.rounds = static_cast<int>(number);
            ++i;
        } else if (arg == "--seed" && has_value) {
            opt.seed_hex = argv[++i];
        } else if (arg == "--hex") {
            opt.hex = true;
        } else if (arg == "--show-private") {
            opt.show_private = true;
        } else {
            std::cerr << "Lỗi: tùy chọn không hợp lệ hoặc thiếu giá trị: " << arg << "\n";
            print_usage(argv[0]);
            return 2;
        }
    }

    try {
        prng_ctx ctx;
        if (opt.seed_hex.empty()) {
            random_init(&ctx);
        } else {
            std::vector<uint8_t> seed;
            if (!parse_seed(opt.seed_hex, seed)) {
                std::cerr << "Lỗi: --seed cần số byte chẵn chữ số hex, tối đa 64 ký tự\n";
                return 2;
            }
            random_init_fixed(&ctx, seed.data(), seed.size());
        }

        // 1. Sinh so nguyen to an toan p va phan tu sinh g
        std::cout << "Đang sinh số nguyên tố an toàn " << opt.bits << " bit...\n" << std::flush;
        const auto start = std::chrono::steady_clock::now();
        const BigInt p = generate_safe_prime(&ctx, opt.bits, opt.rounds);
        const double seconds = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        const BigInt g = generate_generator(&ctx, p);
        std::cout << "Hoàn tất sau " << std::fixed << std::setprecision(3) << seconds << " s\n\n";
        std::cout << "p = " << show(p, opt.hex) << "\n";
        std::cout << "g = " << show(g, opt.hex) << "\n\n";

        // 2. Moi ben sinh khoa rieng
        const BigInt a = generate_private_key(&ctx, p);
        const BigInt b = generate_private_key(&ctx, p);
        if (opt.show_private) {
            std::cout << "a (khóa riêng Alice) = " << show(a, opt.hex) << "\n";
            std::cout << "b (khóa riêng Bob) = " << show(b, opt.hex) << "\n\n";
        }

        // 3. Tinh va trao doi gia tri cong khai
        const BigInt A = modular_exponentiation(g, a, p);
        const BigInt B = modular_exponentiation(g, b, p);
        std::cout << "A = g^a mod p (Alice gửi Bob) = " << show(A, opt.hex) << "\n";
        std::cout << "B = g^b mod p (Bob gửi Alice) = " << show(B, opt.hex) << "\n\n";

        // 4. Moi ben kiem tra gia tri nhan duoc roi tinh bi mat chung
        if (!is_valid_public_value(B, p) || !is_valid_public_value(A, p)) {
            std::cerr << "Lỗi: giá trị công khai nhận được không hợp lệ\n";
            return 1;
        }
        const BigInt alice_shared_secret = modular_exponentiation(B, a, p);
        const BigInt bob_shared_secret = modular_exponentiation(A, b, p);

        // 5. Hien thi ket qua va xac minh bi mat chung trung khop
        const bool matched = alice_shared_secret == bob_shared_secret;
        std::cout << "Bí mật chung Alice nhận được: " << show(alice_shared_secret, opt.hex) << "\n";
        std::cout << "Bí mật chung Bob nhận được: " << show(bob_shared_secret, opt.hex) << "\n";
        std::cout << "Quá trình tính toán đúng không? " << (matched ? "Đúng" : "Sai") << "\n";
        return matched ? 0 : 1;
    } catch (const std::exception& error) {
        std::cerr << "Lỗi: " << error.what() << "\n";
        return 1;
    }
}
