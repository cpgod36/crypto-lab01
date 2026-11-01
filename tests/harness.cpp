// Bo doc lenh cho kiem thu doi chieu: moi dong "op hex hex ..." -> in ket qua.
#define LAB01_NO_MAIN
#include "../project_01_source/main.cpp"

int main() {
    std::string op;
    while (std::cin >> op) {
        if (op == "chacha") {
            std::string key_hex, counter_hex, nonce_hex;
            std::cin >> key_hex >> counter_hex >> nonce_hex;
            uint8_t key[32], nonce[12], out[64];
            for (size_t i = 0; i < 32; ++i) key[i] = static_cast<uint8_t>(std::stoi(key_hex.substr(2 * i, 2), nullptr, 16));
            for (size_t i = 0; i < 12; ++i) nonce[i] = static_cast<uint8_t>(std::stoi(nonce_hex.substr(2 * i, 2), nullptr, 16));
            chacha20_block(key, static_cast<uint32_t>(std::stoul(counter_hex, nullptr, 16)), nonce, out);
            std::cout << to_hex_bytes(out, 64) << "\n";
            continue;
        }
        std::string x, y, z;
        std::cin >> x >> y;
        if (op == "fromdec") {
            std::cout << BigInt::from_decimal(y).to_hex() << "\n";
            continue;
        }
        const BigInt a = BigInt::from_hex(x);
        if (op == "dec") {
            std::cout << a.to_decimal() << "\n";
            continue;
        }
        if (op == "prime") {
            std::cout << (is_probable_prime(a, 40) ? 1 : 0) << "\n";
            continue;
        }
        if (op == "shl" || op == "shr") {
            const size_t shift = static_cast<size_t>(std::stoul(y, nullptr, 16));
            std::cout << (op == "shl" ? a << shift : a >> shift).to_hex() << "\n";
            continue;
        }
        const BigInt b = BigInt::from_hex(y);
        BigInt r;
        if (op == "add") r = a + b;
        else if (op == "sub") r = a - b;
        else if (op == "mul") r = a * b;
        else if (op == "div") r = a / b;
        else if (op == "mod") r = a % b;
        else if (op == "cmp") {
            std::cout << BigInt::compare(a, b) << "\n";
            continue;
        } else if (op == "pow") {
            std::cin >> z;
            r = modular_exponentiation(a, b, BigInt::from_hex(z));
        } else if (op == "powb") {
            std::cin >> z;
            r = modular_exponentiation_binary(a, b, BigInt::from_hex(z));
        } else {
            std::cerr << "phep toan la: " << op << "\n";
            return 2;
        }
        std::cout << r.to_hex() << "\n";
    }
    return 0;
}
