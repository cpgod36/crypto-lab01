# Hướng dẫn cho agent

Repo này là bài Lab 01 của một nhóm 3 sinh viên, môn Nhập môn mã hóa mật mã. Đề bài ở [Lab01.md](Lab01.md). Quy trình dành cho người ở [SETUP.md](SETUP.md). Tài liệu giảng viên cấp thêm nằm trong [docs/](docs/).

## Quy tắc làm việc

1. **Xác định bạn đang hỗ trợ ai.** Nếu chưa biết tên thành viên, phần việc và nhánh, hãy hỏi trước khi sửa file.
2. **Chỉ làm khi được yêu cầu rõ.** Thông tin về nhóm, mục tiêu hay kế hoạch không phải là lệnh bắt đầu viết code. Không tự mở rộng sang phần khác, và không tự viết cả chương trình.
3. **Chỉ sửa phần của thành viên đang hỗ trợ.** Cần đổi phần của người khác, hoặc đổi giao diện dùng chung, thì báo thành viên đó để họ trao đổi với người phụ trách.
4. **Không đụng vào `main`.** Không commit, push hay merge lên `main`. Chỉ commit và push trên nhánh của thành viên khi họ yêu cầu.
5. **Không dùng lệnh git phá hủy** (`push --force`, `reset --hard`, xóa nhánh) nếu chưa được đồng ý.
6. **Giúp thành viên hiểu code.** Thành viên phải tự giải thích được phần của mình, nên hãy nêu lý do của các quyết định kỹ thuật không hiển nhiên.
7. **Báo cáo đúng sự thật.** Chỉ nói "đạt" với thứ đã thực sự chạy. Số liệu trong báo cáo phải là số đo được. Không tự tạo trích dẫn hay nguồn tham khảo mà chưa xác minh.
8. **Không sửa thư viện của giảng viên** (`fips202.c`, `fips202.h`, `prng.h`, `prng.cpp`). Cần thêm gì thì viết ở file của nhóm.

## Phân công

| Thành viên | Nhánh | Code | Báo cáo |
|---|---|---|---|
| Võ Phùng Nhật Long (24120088) | `bigint` | `bigint.h`, `bigint.cpp` | `sections/01_so_lon.tex` |
| Trần Nam Việt (24120155) | `prime-rng` | `random.h`, `random.cpp`, `prime.h`, `prime.cpp` | `sections/02_kiem_tra_nguyen_to.tex`, `sections/03_so_ngau_nhien.tex` |
| Phan Chí Cao (24120026, lead) | `dh-main` | `main.cpp`, `Makefile`, `tests/`, chép thư viện giảng viên vào `project_01_source/lib/` | `sections/04_diffie_hellman.tex`, `05_mo_ta_chuong_trinh.tex`, `06_tu_danh_gia.tex`, `phan_cong.tex`, `main.tex` |

Code nằm trong `project_01_source/`, báo cáo nằm trong `report_src/` (các tệp `sections/` ở trên tính từ thư mục này).

**Hạn nộp: 7:00 sáng thứ Ba 17/11/2026.** Nhóm tự đặt hạn nộp là 22:00 thứ Hai 16/11; lịch theo ngày nằm trong [SETUP.md](SETUP.md).

## Báo cáo

- Viết bằng LaTeX (pdfLaTeX + `vntex`), theo template của khoa trong `report_src/`. Đọc [report_src/README.md](report_src/README.md) để biết cách biên dịch và các lỗi thường gặp: ký tự `_ % & #`, `<<` trong `\texttt`, `[` ở đầu dòng.
- Chỉ sửa tệp phần của thành viên đang hỗ trợ. Tài liệu tham khảo thêm vào khối có tên họ trong `sections/tailieu.tex`.
- Chép cách trình bày từ `sections/vi_du.tex`; không `\input` tệp đó.
- Báo cáo viết cho giảng viên đọc:
  - Không nhắc tới `AGENT.md`, quá trình review hay chuyện nội bộ của nhóm.
  - Số liệu đo trên code cuối, ghi rõ môi trường đo và cấu hình toán hạng.
  - Mỗi tài liệu tham khảo phải có thật và đã được đọc.
- Biên dịch thử hai lần, không lỗi, rồi mới commit. Không commit `main.pdf`.

## Ràng buộc

Code không biên dịch được hoặc chạy lỗi thì phần đó **không có điểm**.

- Viết bằng C++14 trở xuống, chỉ dùng thư viện chuẩn **cộng với thư viện PRNG giảng viên cấp** (`docs/prng_sample/lib/fips202/`). Không dùng GMP, NTL, OpenSSL, Boost. Makefile mẫu có link `-lntl -lgmp`, nhưng chương trình mẫu không dùng chúng; đừng dựa vào đó.
- Tự cài đặt số lớn và việc sinh số nguyên tố.
- `p` tối thiểu 512 bit, số bit đổi được.
- `p` và `(p-1)/2` đều phải nguyên tố.
- Khóa riêng là số ngẫu nhiên trong `[2, p-2]`.
- Nhóm đã quyết định nộp nhiều file (`.h`, `.cpp`, `.c`, `Makefile`) trong `project_01_source/`.

## Môi trường build

Nhiều khả năng người chấm dùng **Linux với g++**: thư viện mẫu gọi `getrandom` qua `<sys/random.h>`, và file chạy mẫu là ELF Linux.

- Thư viện **không** biên dịch được trên Windows MinGW (thiếu `sys/random.h`). Hãy build và test trên Linux hoặc WSL.
- Đã thử: thư viện biên dịch sạch với `g++ -std=c++14 -Wall -Wextra -Wpedantic` trên g++ 16.2.
- Build bằng `Makefile` trong `project_01_source/`, theo mẫu `docs/prng_sample/Makefile`. Lệnh build cũng phải ghi trong báo cáo mục 5. Lệnh dự kiến:

  ```bash
  g++ -std=c++14 -O2 -Wall -Wextra -Wpedantic -I lib/fips202 \
      main.cpp bigint.cpp random.cpp prime.cpp lib/fips202/prng.cpp lib/fips202/fips202.c -o dh
  ```

## Quy tắc code

- Tách khai báo (`.h`, có include guard) và định nghĩa (`.cpp`) như bình thường.
- Không dùng `<bits/stdc++.h>` hay tính năng từ C++17 trở lên.
- `__int128` được phép vì môi trường là g++ (mẫu `u512_sample.h` cũng dùng), nhưng không bắt buộc.
- Lưu file UTF-8.
- Bọc hàm `main()` trong `#ifndef LAB01_NO_MAIN`, vì `tests/harness.cpp` include `main.cpp` và có `main` riêng.
- Biên dịch phải không có lỗi và nên không có cảnh báo với `-Wall -Wextra -Wpedantic`.

## Giao diện dùng chung

Đây là đề xuất để Long và Việt chốt, tên hàm theo `docs/prng_sample/src/dh_sample.h`. Mẫu dùng `uint512_t` cố định; nhóm có thể dùng `BigInt` độ dài động, vì đề cho phép tự viết chương trình khác. Kiểu động đáp ứng yêu cầu đổi số bit dễ hơn; nếu chọn kiểu cố định thì phải có cả kiểu 1024 và 2048 bit, hoặc dùng template.

```cpp
// bigint.h (Long)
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
BigInt modular_exponentiation(const BigInt& base, const BigInt& exp, const BigInt& mod);

// random.h (Việt): bọc thư viện PRNG của giảng viên
void random_init(prng_ctx* ctx);                         // seed 32 byte từ randombytes()
void random_init_fixed(prng_ctx* ctx, const uint8_t* seed, size_t len);  // để kiểm thử lặp lại được
BigInt random_bits(prng_ctx* ctx, size_t bits);
BigInt random_range(prng_ctx* ctx, const BigInt& low, const BigInt& high);  // phân phối đều, gồm cả hai đầu

// prime.h (Việt)
bool is_probable_prime(prng_ctx* ctx, const BigInt& n, int rounds);
BigInt generate_safe_prime(prng_ctx* ctx, size_t bitsize = 512);

// main.cpp (Cao)
BigInt generate_generator(prng_ctx* ctx, const BigInt& p);
BigInt generate_private_key(prng_ctx* ctx, const BigInt& p);
```

## Tài liệu của giảng viên và lỗi đã biết

**[docs/pseudocode-modular-operation.pdf](docs/pseudocode-modular-operation.pdf)**: `mod`, `AddMod`, `MultMod`, `ExpMod`, giữ mọi biến trung gian trong n bit. Đây là gợi ý, không bắt buộc.

- **Vòng lặp của `mod` viết ngược chiều.** PDF định nghĩa `x_i` là hệ số của `2^i`, nhưng `mod` lại duyệt `for i = 0 to n-1`, tức đọc bit thấp trước. Chạy mô phỏng đúng như văn bản thì sai 2000/2000 trường hợp. Phải duyệt từ `i = n-1` xuống `0`, khi đó đúng 2000/2000, và `rem` không vượt quá n bit.
- `MultMod` và `ExpMod` đúng như viết: 300/300 trường hợp khớp `pow` của Python.
- Cách này cần khoảng n lần `AddMod` cho mỗi phép nhân, nên chậm hơn nhiều so với nhân rồi chia (Knuth D) hay Montgomery. Hãy đo trước khi quyết định.

**[docs/prng_sample/](docs/prng_sample/)**: PRNG dựa trên SHAKE128, kèm các file mẫu.

- **Seed "cố định" trong `main_prng.cpp` không thật sự cố định.** `memcpy(seed, "seed", sizeof("seed"))` chỉ chép 5 byte vào mảng 32 byte chưa khởi tạo, nên 27 byte còn lại là rác trên stack. Khi dùng seed cố định để kiểm thử, hãy khởi tạo cả mảng bằng 0 trước.
- Chạy thật thì lấy seed từ `randombytes()`. Hàm này nhận độ dài kiểu `uint8_t`, nên mỗi lần gọi tối đa 255 byte.
- `prng_ctx` không có cơ chế reseed. Keccak-f là hoán vị đảo ngược được, nên trạng thái sponge bị lộ có thể làm lộ cả đầu ra trước đó (không có tính bảo mật lùi). Đây là suy luận lý thuyết, chưa chạy thử; hãy kiểm tra lại với tài liệu về sponge PRNG trước khi đưa vào báo cáo mục 3.
- Đầu ra của `prng_next_*` chính là luồng `SHAKE128(seed)` cắt theo thứ tự, ghép little-endian. Đã kiểm chứng: 42 giá trị liên tiếp (320 byte) khớp `hashlib.shake_128` của Python, nên dùng được làm chuẩn đối chiếu trong `tests/`.

## Điểm dễ sai về kỹ thuật

**Số lớn và lũy thừa mô-đun:**

- Với cách nhân thông thường, tích trung gian dài gấp đôi số bit của `p`. Nếu muốn giữ n bit thì làm theo PDF.
- `x^0 mod 1` phải bằng 0, trong khi code mẫu của đề khởi tạo `result = 1` nên trả về 1.
- Nếu dùng Knuth D: bước cộng trả (D6) rất hiếm gặp, nên phải kiểm thử riêng. `u = {0, 0, 0x80000000, 0x7FFFFFFF}`, `v = {1, 0, 0x80000000}` (limb 32 bit, limb thấp trước) kích hoạt được bước này.

**Sinh số nguyên tố:**

- Phải sàng số nguyên tố nhỏ trên cả `q` và `2q+1`. Ước tính ở 512 bit: khoảng 47.600 ứng viên `q` lẻ nếu không sàng, còn vài trăm phép lũy thừa mô-đun nếu sàng đến 10.000 trở lên.
- Đặt bit cao nhất để `p` đủ số bit, và đặt `q` lẻ.
- Dùng cơ số Miller-Rabin ngẫu nhiên. Mặc định 40 vòng, tức xác suất nhận nhầm hợp số không quá `4^-40`.
- Kiểm thử với số Carmichael (561, 1105, 1729, 41041, 825265).

**Số ngẫu nhiên:**

- Lấy số trong khoảng bằng lấy mẫu rồi loại, không dùng `%` vì gây lệch phân phối.
- Không dùng `rand()` hay `mt19937`.

**Diffie-Hellman:**

- Không dùng `g = 2` mà không phân tích. Với `p = 2q + 1` và `p ≡ 3 (mod 8)`, số 2 có bậc `2q` và làm lộ bit thấp nhất của khóa riêng.
- Cách an toàn: chọn `h` ngẫu nhiên trong `[2, p-2]`, đặt `g = h² mod p`, khi đó `g` luôn có bậc `q`.
- Kiểm tra giá trị công khai nhận được: nằm trong `[2, p-2]` và `x^q mod p = 1`.

## Trạng thái kiểm thử

`tests/` được viết cho một bản code cũ đã bị xóa, nên **hiện chưa chạy được** và cần Cao cập nhật:

- Chuyển sang giao diện có `prng_ctx*` ở trên.
- Bỏ nhánh ChaCha20 (nhóm không còn dùng), thay bằng đối chiếu PRNG với `hashlib.shake_128`.
- Chạy trên Linux/WSL.

Phần đối chiếu số học đã chạy được trên bản cũ. Phần kiểm tra đầu cuối bằng `sympy` chưa từng chạy hết, nên nếu nó báo lỗi thì đừng vội kết luận lỗi ở chương trình mới.

## Commit

- Viết mô tả ngắn theo dạng `<phần>: <việc đã làm>`, ví dụ `prime: them sang so nguyen to nho`.
- Chỉ add các file liên quan, không dùng `git add -A`.
- Không commit file build, file zip, hay thông tin bí mật.
