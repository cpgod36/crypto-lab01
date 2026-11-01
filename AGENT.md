# Hướng dẫn cho agent

Repo này là bài Lab 01 của một nhóm 3 sinh viên, môn Nhập môn mã hóa mật mã. Đề bài ở [Lab01.md](Lab01.md). Quy trình dành cho người ở [SETUP.md](SETUP.md).

## Quy tắc làm việc

1. **Xác định bạn đang hỗ trợ ai.** Nếu chưa biết tên thành viên, phần việc và nhánh, hãy hỏi trước khi sửa file.
2. **Chỉ làm khi được yêu cầu rõ.** Thông tin về nhóm, mục tiêu hay kế hoạch không phải là lệnh bắt đầu viết code. Không tự mở rộng sang phần khác, và không tự viết cả chương trình.
3. **Chỉ sửa phần của thành viên đang hỗ trợ.** Cần đổi phần của người khác, hoặc đổi giao diện `BigInt`, thì báo thành viên đó để họ trao đổi với người phụ trách.
4. **Không đụng vào `main`.** Không commit, push hay merge lên `main`. Chỉ commit và push trên nhánh của thành viên khi họ yêu cầu.
5. **Không dùng lệnh git phá hủy** (`push --force`, `reset --hard`, xóa nhánh) nếu chưa được đồng ý.
6. **Giúp thành viên hiểu code.** Thành viên phải tự giải thích được phần của mình, nên hãy nêu lý do của các quyết định kỹ thuật không hiển nhiên.
7. **Báo cáo đúng sự thật.** Chỉ nói "đạt" với thứ đã thực sự chạy. Số liệu trong báo cáo phải là số đo được. Không tự tạo trích dẫn hay nguồn tham khảo mà chưa xác minh.

## Phân công

| Thành viên | Nhánh | File | Báo cáo |
|---|---|---|---|
| Võ Phùng Nhật Long (24120088) | `bigint` | `bigint.cpp` | `report_src/01-bigint.md` |
| Trần Nam Việt (24120155) | `prime-rng` | `random.cpp`, `prime.cpp` | `report_src/02-primality.md`, `report_src/03-randomness.md` |
| Phan Chí Cao (24120026, lead) | `dh-main` | `main.cpp`, `tests/` | `report_src/04-dh-application.md`, `05-program.md`, `06-self-review.md` |

Các file code nằm trong `project_01_source/`. Hiện chưa có file nào trong số này; người phụ trách sẽ tạo khi bắt đầu.

## Ràng buộc từ đề bài

Code không biên dịch được hoặc chạy lỗi thì phần đó **không có điểm**.

- Chỉ dùng C/C++ từ C++14 trở xuống, và chỉ dùng thư viện chuẩn. Không dùng GMP, OpenSSL, Boost.
- Tự cài đặt việc sinh số nguyên tố. Trong lúc chờ giảng viên trả lời, số lớn cũng tự cài.
- `p` tối thiểu 512 bit, số bit đổi được.
- `p` và `(p-1)/2` đều phải nguyên tố.
- Khóa riêng là số ngẫu nhiên trong `[2, p-2]`.
- Bài nộp chỉ gồm `*.cpp` và `*.pdf`, theo cấu trúc trong [SETUP.md](SETUP.md).

## Quy tắc code

**Tổ chức file.** Đề chỉ liệt kê `*.cpp`, và chưa biết người chấm dùng `g++ main.cpp` hay `g++ *.cpp`, nên cả hai lệnh đều phải chạy được:

- Không tạo file `.h`. `main.cpp` include trực tiếp các `.cpp` khác.
- Mỗi file có include guard và tự include những gì nó cần.
- Mọi hàm tự do và biến toàn cục đều khai báo `inline`, hoặc đặt trong class, để không bị lỗi trùng định nghĩa khi link.
- Bọc hàm `main()` trong `#ifndef LAB01_NO_MAIN`, vì `tests/harness.cpp` include `main.cpp` và có `main` riêng.

**Tính khả chuyển:**

- Không dùng `__int128`, `<bits/stdc++.h>`, `__builtin_*` hay tính năng từ C++17 trở lên.
- Dùng limb `uint32_t` với giá trị trung gian `uint64_t`.
- Lưu file có BOM UTF-8. Mọi chuỗi có tiếng Việt phải dùng tiền tố `u8`, nếu không MSVC sẽ làm hỏng ký tự (báo C4566). Trên Windows, gọi `SetConsoleOutputCP(CP_UTF8)` khi vào `main`.
- Không yêu cầu thêm cờ link. Ví dụ, nếu dùng `BCryptGenRandom` thì nạp động bằng `LoadLibraryA`, không dùng `-lbcrypt`.

Lệnh biên dịch phải không có lỗi và nên không có cảnh báo:

```bash
g++ -std=c++14 -O2 -Wall -Wextra -pedantic main.cpp -o dh
```

## Giao diện dùng chung

Đây là đề xuất để Long và Việt chốt. `tests/harness.cpp` đang gọi đúng các tên này. Nếu đổi thì sửa `tests/` cho khớp.

```cpp
// bigint.cpp (Long)
class BigInt {
public:
    BigInt();
    BigInt(uint64_t value);
    static BigInt from_hex(const std::string&);
    static BigInt from_decimal(const std::string&);
    std::string to_hex() const;
    std::string to_decimal() const;
    bool is_zero() const;
    bool is_odd() const;
    size_t bit_length() const;
    bool bit(size_t index) const;
    static int compare(const BigInt&, const BigInt&);  // -1, 0, 1
    uint32_t mod_small(uint32_t divisor) const;
    // Cùng các toán tử: + - * / % << >> == != < <= > >=
    // Phép trừ cho kết quả âm phải ném ngoại lệ.
};
BigInt modular_exponentiation(const BigInt& base, const BigInt& exponent, const BigInt& mod);
BigInt modular_exponentiation_binary(BigInt base, BigInt exponent, const BigInt& mod);  // để đối chiếu

// random.cpp (Việt)
BigInt random_bits(size_t bits);
BigInt random_range(const BigInt& low, const BigInt& high);  // phân phối đều, gồm cả hai đầu

// prime.cpp (Việt)
bool is_probable_prime(const BigInt& n, int rounds);
BigInt generate_safe_prime(int bit_size, int rounds = 40);

// main.cpp (Cao)
BigInt generate_generator(const BigInt& p);
BigInt generate_private_key(const BigInt& p);
```

`tests/diff_test.py` còn cần chương trình có các tùy chọn `--bits N`, `--hex`, `--show-private`, và in các dòng bắt đầu bằng `p`, `g`, `a`, `b`, `A`, `B`, cùng dòng chứa `nhận được: 0x...` và chữ `Đúng`.

`tests/harness.cpp` còn gọi `chacha20_block` và `to_hex_bytes`. Nếu bộ sinh ngẫu nhiên không dùng ChaCha20, hãy bỏ nhánh `chacha` ở cả `harness.cpp` và `diff_test.py`.

## Điểm dễ sai về kỹ thuật

**Số lớn và lũy thừa mô-đun:**

- Tích trung gian dài gấp đôi số bit của `p`. Dùng bình phương và nhân; Montgomery giúp nhanh hơn với mô-đun lẻ.
- `x^0 mod 1` phải bằng 0, trong khi code mẫu của đề khởi tạo `result = 1` nên trả về 1.
- Bước cộng trả (D6) của Knuth D rất hiếm gặp, nên phải kiểm thử riêng. `u = {0, 0, 0x80000000, 0x7FFFFFFF}`, `v = {1, 0, 0x80000000}` (limb thấp trước) kích hoạt được bước này.

**Sinh số nguyên tố:**

- Phải sàng số nguyên tố nhỏ trên cả `q` và `2q+1`. Ước tính ở 512 bit: khoảng 47.600 ứng viên `q` lẻ nếu không sàng, còn vài trăm phép lũy thừa mô-đun nếu sàng đến 10.000 trở lên.
- Đặt bit cao nhất để `p` đủ số bit, và đặt `q` lẻ.
- Dùng cơ số Miller-Rabin ngẫu nhiên. Mặc định 40 vòng, tức xác suất nhận nhầm hợp số không quá `4^-40`.
- Kiểm thử với số Carmichael (561, 1105, 1729, 41041, 825265), là các hợp số qua được Fermat với mọi cơ số nguyên tố cùng nhau.

**Số ngẫu nhiên:**

- Không dùng `rand()` hay `mt19937`. Không nên tin `std::random_device` vì một số bản MinGW cũ trả về dãy cố định.
- Lấy entropy từ hệ điều hành (`BCryptGenRandom`, `/dev/urandom`). Nếu thất bại thì báo lỗi và dừng, không lùi về nguồn yếu.
- Lấy số trong khoảng bằng lấy mẫu rồi loại, không dùng `%` vì gây lệch phân phối.

**Diffie-Hellman:**

- Không dùng `g = 2` mà không phân tích. Với `p = 2q + 1` và `p ≡ 3 (mod 8)`, số 2 có bậc `2q` và làm lộ bit thấp nhất của khóa riêng.
- Cách an toàn: chọn `h` ngẫu nhiên trong `[2, p-2]`, đặt `g = h² mod p`, khi đó `g` luôn có bậc `q`.
- Kiểm tra giá trị công khai nhận được: nằm trong `[2, p-2]` và `x^q mod p = 1`.

## Trạng thái kiểm thử

`tests/` được viết cho một bản code cũ đã bị xóa theo quyết định của nhóm, nên hiện chưa chạy được.

- Phần đối chiếu số học đã chạy được trên bản cũ. Phần kiểm tra đầu cuối bằng `sympy` chưa từng chạy hết, nên nếu nó báo lỗi thì đừng vội kết luận lỗi ở chương trình mới.
- Đường chạy trên Linux (`/dev/urandom`) chưa được thử.

Khi `main.cpp` có đủ các hàm, hãy chạy theo lệnh trong [SETUP.md](SETUP.md) và báo lại kết quả thật.

## Commit

- Viết mô tả ngắn theo dạng `<phần>: <việc đã làm>`, ví dụ `prime: them sang so nguyen to nho`.
- Chỉ add các file liên quan, không dùng `git add -A`.
- Không commit file build, file zip, hay thông tin bí mật.
