// Phu trach: Cao.
// Chuong trinh chinh: Alice va Bob trao doi khoa Diffie-Hellman va xac minh bi mat chung.
//
// Bien dich: make  (hoac g++ -std=c++14 -O2 *.cpp -o dh)
// Chay:      ./dh [--bits N] [--rounds R] [--hex] [--show-private] [--seed HEX]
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

const long long MIN_BITS = 512;  // de bai yeu cau p toi thieu 512 bit
// Thoi gian sinh p tang rat nhanh theo so bit: do tren may cua nhom, 512 bit mat duoi 1 s,
// 1024 bit vai giay, 2048 bit tu vai chuc giay den vai phut. Tren 4096 bit khong con thuc te.
const long long MAX_BITS = 4096;
const long long SLOW_BITS = 2048;  // tu muc nay tro len thi canh bao co the chay lau
const long long MIN_ROUNDS = 1;
const long long MAX_ROUNDS = 256;
const size_t MAX_SEED_BYTES = 32;

struct Options {
    size_t bits = 512;            // so bit cua p
    int rounds = 40;              // so vong Miller-Rabin
    bool hex = false;             // in so dang hex thay vi thap phan
    bool show_private = false;
    bool fixed_seed = false;      // false: lay seed tu he dieu hanh
    std::vector<uint8_t> seed;
};

void print_usage(const char* program) {
    std::cout << "Cách dùng: " << program << " [tùy chọn]\n"
              << "  --bits N         Số bit của p, " << MIN_BITS << " <= N <= " << MAX_BITS << " (mặc định 512)\n"
              << "  --rounds R       Số vòng Miller-Rabin, " << MIN_ROUNDS << " <= R <= " << MAX_ROUNDS
              << " (mặc định 40)\n"
              << "  --hex            In số ở dạng hex\n"
              << "  --show-private   In cả khóa riêng a, b (chỉ để kiểm tra)\n"
              << "  --seed HEX       Seed cố định (chuỗi hex, tối đa " << MAX_SEED_BYTES
              << " byte), để chạy lặp lại được khi kiểm thử\n"
              << "  --help           In hướng dẫn này\n";
}

int usage_error(const char* program, const std::string& message) {
    std::cerr << "Lỗi: " << message << "\n";
    print_usage(program);
    return 2;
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
    if (text.empty() || text.size() % 2 != 0 || text.size() > 2 * MAX_SEED_BYTES) return false;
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
        if (arg == "--help" || arg == "-h") {
            print_usage(argv[0]);
            return 0;
        } else if (arg == "--hex") {
            opt.hex = true;
        } else if (arg == "--show-private") {
            opt.show_private = true;
        } else if (arg == "--bits" || arg == "--rounds" || arg == "--seed") {
            if (i + 1 >= argc) return usage_error(argv[0], "thiếu giá trị sau " + arg);
            const std::string value = argv[++i];
            long long number = 0;
            if (arg == "--bits") {
                if (!parse_number(value, MIN_BITS, MAX_BITS, number)) {
                    return usage_error(argv[0], "--bits cần số nguyên từ " + std::to_string(MIN_BITS) + " đến " +
                                                    std::to_string(MAX_BITS) + ", nhận được: " + value);
                }
                opt.bits = static_cast<size_t>(number);
            } else if (arg == "--rounds") {
                if (!parse_number(value, MIN_ROUNDS, MAX_ROUNDS, number)) {
                    return usage_error(argv[0], "--rounds cần số nguyên từ " + std::to_string(MIN_ROUNDS) + " đến " +
                                                    std::to_string(MAX_ROUNDS) + ", nhận được: " + value);
                }
                opt.rounds = static_cast<int>(number);
            } else {
                if (!parse_seed(value, opt.seed)) {
                    return usage_error(argv[0], "--seed cần chuỗi hex có số chữ số chẵn, tối đa " +
                                                    std::to_string(2 * MAX_SEED_BYTES) + " chữ số (" +
                                                    std::to_string(MAX_SEED_BYTES) + " byte), nhận được: " + value);
                }
                opt.fixed_seed = true;
            }
        } else {
            return usage_error(argv[0], "tùy chọn không hợp lệ: " + arg);
        }
    }

    try {
        prng_ctx ctx;
        if (opt.fixed_seed) {
            random_init_fixed(&ctx, opt.seed.data(), opt.seed.size());
        } else {
            random_init(&ctx);
        }

        // 1. Sinh so nguyen to an toan p va phan tu sinh g
        std::cout << "Đang sinh số nguyên tố an toàn " << opt.bits << " bit...\n";
        if (static_cast<long long>(opt.bits) >= SLOW_BITS) {
            std::cout << "Lưu ý: với " << opt.bits << " bit, việc sinh p có thể mất từ vài chục giây đến vài phút"
                      << " (thời gian thay đổi nhiều giữa các lần chạy).\n";
        }
        std::cout << std::flush;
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
