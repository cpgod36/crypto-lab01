# Tài liệu ôn vấn đáp: Phan Chí Cao

Vấn đáp: chiều Chủ nhật 29/11/2026, online qua Discord. Kế hoạch chung ở issue #31, checklist riêng ở issue #30.

**Mục tiêu:** tự giải thích được, bằng lời của mình, ý nghĩa của từng dòng trong `dh.cpp`, `main.cpp` và các tệp biên dịch, cùng từng câu trong báo cáo mục 4, 5, 6. Ngoài ra nắm ý chính phần của Long và Việt.

**Cách học:**
- Mở song song tài liệu này với mã nguồn (bản tải từ Moodle hoặc thư mục `project_01_source/`) và bản PDF báo cáo.
- Với mỗi khối code, đọc phần giải thích ở đây, rồi **gấp tài liệu lại và tự giảng lại thành tiếng**.
- Phần 6 (sửa code tại chỗ): tự làm trước khi mở đáp án.

Mục lục:
1. [Bức tranh tổng thể](#1-bức-tranh-tổng-thể)
2. [`dh.cpp` từng dòng](#2-dhcpp-từng-dòng)
3. [`main.cpp` từng dòng](#3-maincpp-từng-dòng)
4. [Biên dịch: `Makefile`, `prng_lib.cpp`, `README.txt`](#4-biên-dịch-makefile-prng_libcpp-readmetxt)
5. [Báo cáo mục 4, 5, 6 và bảng phân công](#5-báo-cáo-mục-4-5-6-và-bảng-phân-công)
6. [Bài tập sửa code tại chỗ (có đáp án)](#6-bài-tập-sửa-code-tại-chỗ)
7. [Câu hỏi vấn đáp dự kiến](#7-câu-hỏi-vấn-đáp-dự-kiến)
8. [Phần của Long và Việt: những ý phải nắm](#8-phần-của-long-và-việt-những-ý-phải-nắm)
9. [Kịch bản quay video demo](#9-kịch-bản-quay-video-demo)
10. [Checklist ngày vấn đáp](#10-checklist-ngày-vấn-đáp)

---

## 1. Bức tranh tổng thể

### Chương trình làm gì
Chương trình mô phỏng Alice và Bob trao đổi khóa Diffie–Hellman trong một tiến trình:
1. Sinh số nguyên tố an toàn `p = 2q + 1` (cả `p` và `q` đều nguyên tố), mặc định 512 bit.
2. Sinh phần tử sinh `g` của nhóm con bậc `q`.
3. Alice và Bob mỗi người sinh khóa riêng `a`, `b` ngẫu nhiên trong `[2, p−2]`.
4. Tính giá trị công khai `A = g^a mod p`, `B = g^b mod p`.
5. Mỗi bên kiểm tra giá trị nhận được, rồi tính bí mật chung: Alice `s = B^a mod p`, Bob `s = A^b mod p`.
6. So sánh hai bí mật, in "Đúng" nếu bằng nhau.

Hai bên ra cùng kết quả vì `B^a = (g^b)^a = g^(ab) = (g^a)^b = A^b (mod p)`.

### Các mô-đun và quan hệ
```
main.cpp  (Cao)  ──►  dh.cpp     (Cao)   generate_generator, generate_private_key, is_valid_public_value
    │                    │
    ├──►  prime.cpp (Việt) generate_safe_prime, is_probable_prime
    │                    │
    ├──►  random.cpp(Việt) random_init, random_bits, random_range ──► lib/fips202 (giảng viên: SHAKE128 + getrandom)
    │
    └──►  bigint.cpp(Long) BigInt, modular_exponentiation  ◄── mọi mô-đun đều dùng
```
Mỗi mô-đun có một tệp `.h` khai báo giao diện và một tệp `.cpp` cài đặt. `prng_lib.cpp` gộp thư viện của giảng viên (xem phần 4).

---

## 2. `dh.cpp` từng dòng

Mở [`project_01_source/dh.cpp`](../../project_01_source/dh.cpp). Giao diện khai báo ở `dh.h` (3 hàm, dòng 9–16).

### Dòng 1–7: phần đầu tệp
- Dòng 1–2: chú thích người phụ trách và ý tưởng: DH trên **nhóm con bậc `q`** của `Z_p*`.
- Dòng 3: `#include "dh.h"` để trình biên dịch kiểm tra chữ ký hàm khớp với khai báo.
- Dòng 5: `<stdexcept>` để dùng `std::invalid_argument`.
- Dòng 7: `random.h` vì cần `random_range` (của Việt) để sinh số ngẫu nhiên đều.

### Dòng 9–22: phần nội bộ (`namespace` ẩn danh)
`namespace { ... }` làm các tên bên trong **chỉ thấy được trong tệp này**, tránh trùng tên với tệp khác khi liên kết.

- **Dòng 13, `MAX_GENERATOR_ATTEMPTS = 64`:** số lần thử tối đa khi tìm `g`. Với `p` an toàn, lần thử **đầu tiên luôn thành công** (chứng minh ở dưới), nên vượt quá 64 lần chỉ xảy ra khi `p` sai. Đây là chốt an toàn, tránh lặp vô hạn.
- **Dòng 16–20, `require_valid_modulus`:** cả ba hàm đều cần khoảng `[2, p−2]` khác rỗng và `q = (p−1)/2` nguyên, tức `p` lẻ và `p ≥ 5`. Nếu không thỏa thì ném `std::invalid_argument`.
  - Hỏi xoáy "sao lại là 5?": với `p = 5` thì `[2, p−2] = [2, 3]` vẫn khác rỗng; với `p = 3` thì `[2, 1]` rỗng.

### Dòng 24–41: `generate_generator`, phần quan trọng nhất của bạn
Chú thích dòng 24–29 là chứng minh. Bạn phải **tự chứng minh được trên giấy**:

1. `Z_p*` có `p − 1 = 2q` phần tử. Bậc của mọi phần tử chia hết bậc nhóm (định lý Lagrange), nên chỉ có thể là **1, 2, q hoặc 2q** (vì `q` nguyên tố).
2. Chọn `h` trong `[2, p−2]`, tức `h ≠ 1` và `h ≠ p−1`. Đặt `g = h² mod p`.
3. `g^q = h^(2q) = h^(p−1) ≡ 1 (mod p)` theo **định lý Fermat nhỏ**, nên bậc của `g` chia hết `q`, tức bằng 1 hoặc `q`.
4. `g ≠ 1`, vì phương trình `x² ≡ 1 (mod p)` chỉ có hai nghiệm `x ≡ ±1` (trong trường, đa thức bậc 2 có tối đa 2 nghiệm), mà `h ∉ {1, p−1}`.
5. Vậy bậc của `g` **đúng bằng `q`**.

Code:
- Dòng 33: `q = (p − 1) >> 1`. Dịch phải 1 bit tức là chia 2.
- Dòng 35: `h` ngẫu nhiên đều trong `[2, p−2]` bằng `random_range`.
- Dòng 36: `g = h² mod p`, dùng `modular_exponentiation` của Long với số mũ 2.
- Dòng 38: **kiểm tra lại** `g ≠ 1` và `g^q mod p = 1` thay vì chỉ tin lý thuyết, để phát hiện trường hợp `p` không phải số nguyên tố an toàn.
- Dòng 40: hết 64 lần mà không được thì ném lỗi.

**Vì sao không dùng `g = 2` như chương trình mẫu của đề?**
- Mỗi `p` an toàn lớn hơn 5 đều có `p ≡ 3 (mod 4)`, nên `p ≡ 3` hoặc `7 (mod 8)`. Số 2 là thặng dư bậc hai khi và chỉ khi `p ≡ ±1 (mod 8)`.
- Nếu `p ≡ 3 (mod 8)`: 2 **không** là thặng dư bậc hai, nên có bậc `2q`. Khi đó `A = 2^a` là thặng dư bậc hai **khi và chỉ khi `a` chẵn**. Ai cũng tính được ký hiệu Legendre `(A/p) = A^q mod p` (ra 1 hoặc `p−1`), nên **lộ bit thấp nhất của khóa riêng `a`**.
- Nếu `p ≡ 7 (mod 8)`: 2 là thặng dư bậc hai, có bậc `q`, nên dùng được. Đây là lý do các nhóm RFC 7919 dùng `g = 2`: số nguyên tố của chúng có dạng `…·2^64 − 1`, tức `p ≡ 7 (mod 8)`.
- Chương trình sinh `p` ngẫu nhiên nên không kiểm soát được `p mod 8`. Vì vậy chọn `g = h²`, vì mọi bình phương đều là thặng dư bậc hai, nên luôn có bậc `q`.
- Thêm một ý: mỗi thặng dư bậc hai có đúng hai căn `±h`, nên `g` phân phối đều trên các thặng dư bậc hai khác 1.

### Dòng 43–47: `generate_private_key`
- Đề bài yêu cầu khóa riêng ngẫu nhiên trong `[2, p−2]`, nên dòng 46 gọi `random_range(ctx, 2, p−2)`, vốn phân phối đều nhờ lấy mẫu loại bỏ (phần của Việt).
- Hỏi xoáy "vì sao bỏ 0, 1, p−1?":
  - `a = 0` cho `A = 1`; `a = 1` cho `A = g`, lộ ngay `a`.
  - `a = p−1` cho `A = g^(p−1) = 1`.
- Hỏi xoáy "không gian khóa thực sự?": vì `g` có bậc `q`, hai khóa `a` và `a + q` cho cùng `A`, nên chỉ có khoảng `q ≈ 2^511` khóa khác nhau. Vẫn đủ lớn; báo cáo mục 4.1 có ghi.

### Dòng 49–57: `is_valid_public_value`
Kiểm tra giá trị `Y` nhận được từ bên kia:
- **Dòng 54:** loại `Y < 2` và `Y > p−2`, tức loại `0`, `1`, `p−1`.
  - `Y = 0`: bí mật = 0.
  - `Y = 1`: bí mật = 1.
  - `Y = p−1`: bí mật chỉ là 1 hoặc `p−1`.

  Kẻ tấn công gửi các giá trị này thì đoán được bí mật.
- **Dòng 55–56:** `Y^q mod p == 1`, tức `Y` thuộc nhóm con bậc `q` (là thặng dư bậc hai).
  - Với `2 ≤ Y ≤ p−2`, `Y` chỉ có bậc `q` hoặc `2q`. Điều kiện này loại các phần tử bậc `2q`.
  - Nếu chấp nhận phần tử bậc `2q`, bí mật `Y^a` là thặng dư bậc hai khi và chỉ khi `a` chẵn, nên bên gửi suy ra được tính chẵn lẻ của khóa riêng bên nhận.
- Hai điều kiện cùng nhau đảm bảo `Y` có bậc đúng bằng `q`.
- **Lưu ý:** chú thích dòng 49–51 trong code viết gọn ("ép bí mật chung về nhóm con nhỏ {1} hoặc {1, p−1}"); ý này đúng cho các giá trị 0, 1, `p−1`. Lý do của điều kiện thứ hai là chuyện tính chẵn lẻ ở trên. Báo cáo mục 4.3 viết đầy đủ.
- Kiểm tra này **không** chống được tấn công người đứng giữa: kẻ tấn công chỉ cần gửi giá trị hợp lệ của chính nó. Muốn chống thì phải xác thực, ví dụ chữ ký số như trong TLS.

---

## 3. `main.cpp` từng dòng

Mở [`project_01_source/main.cpp`](../../project_01_source/main.cpp).

### Dòng 1–18: phần đầu
- Dòng 4–5: cách biên dịch và cách chạy.
- Dòng 6–13: thư viện chuẩn.
  - `<chrono>`: đo thời gian.
  - `<iomanip>`: `std::setprecision` khi in thời gian.
  - `<vector>`: lưu seed.
  - `<cstdlib>`: `std::atoll`.
- Dòng 15–18: giao diện bốn mô-đun.

### Dòng 20–38: hằng số và cấu hình
- `MIN_BITS = 512`: đề yêu cầu tối thiểu 512 bit.
- `MAX_BITS = 4096`: trên mức này thời gian sinh `p` không còn thực tế (2048 bit đã mất từ vài chục giây đến vài phút).
- `SLOW_BITS = 2048`: từ mức này thì in cảnh báo.
- `MIN_ROUNDS = 1`, `MAX_ROUNDS = 256`: giới hạn số vòng Miller–Rabin.
- `MAX_SEED_BYTES = 32`: seed cố định tối đa 32 byte.
- `struct Options` (dòng 31–38): gom mọi tùy chọn dòng lệnh và giá trị mặc định (512 bit, 40 vòng, in thập phân, không in khóa riêng, seed từ hệ điều hành).

### Dòng 40–56: in hướng dẫn và báo lỗi
- `print_usage`: in danh sách tùy chọn, có chèn giá trị hằng số để hướng dẫn luôn khớp giới hạn thật.
- `usage_error`: in "Lỗi: …" ra **stderr**, in hướng dẫn, rồi trả **mã thoát 2**, quy ước cho "tham số không hợp lệ".

### Dòng 58–65: `parse_number`
- Từ chối chuỗi rỗng hoặc **dài hơn 9 ký tự**, để `atoll` không bị tràn số và chặn các số khổng lồ.
- Chỉ chấp nhận chữ số `0–9`, nên số âm như `-512` hay `1e3` đều bị từ chối.
- Cuối cùng kiểm tra giá trị nằm trong `[low, high]`.

### Dòng 67–76: `parse_seed`
- Seed là chuỗi hex có **số chữ số chẵn** (2 chữ số hex = 1 byte), tối đa 64 chữ số (32 byte).
- Mỗi cặp ký tự được kiểm tra chỉ gồm `0-9a-fA-F`, rồi đổi sang byte bằng `std::stoul(…, 16)`.

### Dòng 78–80: `show`
In số lớn dạng hex (có `0x`) hoặc thập phân, tùy tùy chọn `--hex`.

### Dòng 84–122: đọc tham số dòng lệnh
- Duyệt `argv[1]` … `argv[argc−1]`.
- `--help` / `-h`: in hướng dẫn, thoát 0.
- `--hex`, `--show-private`: bật cờ.
- `--bits`, `--rounds`, `--seed` cần một giá trị đi sau: dòng 96 kiểm tra có giá trị không, dòng 97 lấy giá trị (`++i` để bỏ qua nó ở vòng sau).
- Giá trị sai thì báo lỗi cụ thể kèm khoảng hợp lệ và giá trị đã nhận (dòng 100–116).
- Tùy chọn lạ: báo lỗi, thoát 2 (dòng 120).

### Dòng 124–130: khởi tạo bộ sinh số ngẫu nhiên
- `prng_ctx ctx`: trạng thái SHAKE128 (kiểu do thư viện của giảng viên định nghĩa).
- Có `--seed` thì `random_init_fixed`, cho kết quả lặp lại được để kiểm thử. Không có thì `random_init`: seed 32 byte từ `getrandom` của hệ điều hành.
- Cả khối nằm trong `try`, để mọi ngoại lệ từ các mô-đun được bắt ở dòng 175.

### Dòng 132–145: bước 1, sinh `p` và `g`
- Dòng 134–137: in cảnh báo nếu số bit từ 2048 trở lên.
- Dòng 138: `std::flush` để dòng "Đang sinh…" hiện ra **ngay**, trước khi chương trình bận tính.
- Dòng 139–141: đo thời gian **chỉ bước sinh `p`**, bằng `steady_clock` (đồng hồ không bị chỉnh giờ).
- Dòng 142: sinh `g` (phần 2).

### Dòng 147–153: bước 2, khóa riêng
Hai lần gọi `generate_private_key` cho Alice và Bob. Chỉ in khóa riêng khi có `--show-private`; khóa riêng là bí mật, chỉ in khi kiểm thử.

### Dòng 155–159: bước 3, giá trị công khai
`A = g^a mod p`, `B = g^b mod p`, dùng `modular_exponentiation` của Long.

### Dòng 161–167: bước 4, kiểm tra rồi tính bí mật chung
- Dòng 162: Alice kiểm tra `B`, Bob kiểm tra `A`. Vì mô phỏng trong một tiến trình nên kiểm tra cả hai ở cùng một chỗ; trong thực tế mỗi bên chỉ kiểm tra giá trị **mình nhận được**.
- Không hợp lệ thì báo lỗi, thoát 1. Trường hợp này gần như không bao giờ xảy ra: chỉ khi `a` hoặc `b` đúng bằng `q`, xác suất khoảng `2^-511`.
- Dòng 166–167: Alice tính `B^a`, Bob tính `A^b`.

### Dòng 169–178: bước 5, so sánh và mã thoát
- In hai bí mật, in "Đúng" hoặc "Sai".
- **Mã thoát:** 0 khi khớp; 1 khi không khớp hoặc có ngoại lệ (dòng 175–177); 2 khi tham số sai (từ `usage_error`).

---

## 4. Biên dịch: `Makefile`, `prng_lib.cpp`, `README.txt`

### Vì sao chỉ chạy trên Linux/WSL
Thư viện của giảng viên (`lib/fips202/prng.h`) `#include <sys/random.h>` để gọi `getrandom`. Thư viện này có trong glibc 2.25 trở lên, nhưng **không có** trong MinGW hay MSVC trên Windows. Bấm "Run" từng tệp trên Windows sẽ báo lỗi:
- thiếu `sys/random.h`; hoặc
- `undefined reference`, vì chỉ biên dịch một tệp riêng lẻ.

### `prng_lib.cpp` (5 dòng)
Tệp này `#include` trực tiếp `lib/fips202/fips202.c` và `lib/fips202/prng.cpp`, gộp thư viện của giảng viên vào **một đơn vị biên dịch**. Nhờ vậy lệnh `g++ -std=c++14 *.cpp -o dh` trong thư mục nộp biên dịch được mà không cần liệt kê tệp trong `lib/`, và không phải sửa tệp nào của giảng viên.

Hệ quả cần biết: **không được** thêm `lib/fips202/*.c*` vào lệnh biên dịch. Làm vậy thì mỗi hàm bị định nghĩa hai lần, gây lỗi `multiple definition` khi liên kết. `README.txt` có cảnh báo điều này.

### `Makefile` (32 dòng)
- Dòng 5: `CXX ?= g++`, trình biên dịch mặc định là g++, có thể đổi bằng biến môi trường (ví dụ `make CXX=clang++`).
- Dòng 6: `-std=c++14` (đề yêu cầu C++14 trở xuống), `-O2` tối ưu, `-Wall -Wextra -Wpedantic` bật cảnh báo.
- Dòng 7: `-MMD -MP` sinh tệp `.d` ghi tệp `.cpp` nào phụ thuộc tệp `.h` nào. Sửa `.h` thì `make` tự biên dịch lại đúng các tệp liên quan (dòng 32 nạp các tệp `.d`).
- Dòng 9–14: tệp trung gian `.o` đặt trong `build/`; danh sách 6 tệp nguồn, có `prng_lib.cpp`.
- Dòng 20–21: liên kết các `.o` thành `dh`.
- Dòng 23–24: quy tắc mẫu, biên dịch từng `.cpp` thành `build/*.o`. `| $(BUILD)` nghĩa là cần thư mục `build` tồn tại trước.
- Dòng 29–30: `make clean` xóa `build/` và `dh`.

### Lệnh cần thuộc
```bash
wsl
cd /mnt/d/HCMUS/CRYPTO/LAB1/project_01_source   # hoặc thư mục giải nén bài tải từ Moodle
make                       # hoặc: g++ -std=c++14 -O2 *.cpp -o dh
./dh
./dh --help
./dh --bits 1024
./dh --hex --show-private
./dh --seed 4c616230312d4448 --hex --show-private   # ra đúng kết quả mẫu ở báo cáo mục 5.3
```

---

## 5. Báo cáo mục 4, 5, 6 và bảng phân công

Bạn đứng tên phần viết báo cáo, nên cần nắm **mọi mục**. Dưới đây là các ý chính của mục 4, 5, 6 cùng nguồn gốc các con số.

### Mục 4: Trao đổi khóa Diffie–Hellman
- **4.1 Giao thức:** các bước, sơ đồ Alice–Bob, không gian khóa thực tế khoảng `q`.
  - **Cơ sở an toàn:** kẻ nghe lén thấy `p, g, A, B`.
    - Tìm `a` từ `A` là **bài toán logarit rời rạc**.
    - Tính `g^(ab)` từ `g^a`, `g^b` là **bài toán CDH**.
  - **Pohlig–Hellman:** đưa logarit rời rạc về các nhóm con ứng với thừa số nguyên tố của bậc nhóm, nên bậc nhóm phải có thừa số nguyên tố lớn. Số nguyên tố an toàn có `p − 1 = 2q`, chỉ có hai thừa số 2 và `q`.
- **4.2 Chọn phần tử sinh:** chứng minh `g = h²` có bậc `q`, và rò rỉ khi `g = 2` với `p ≡ 3 (mod 8)` (xem phần 2).
- **4.3 Kiểm tra giá trị công khai:** hai điều kiện, và vì sao không chống được tấn công người đứng giữa.
- **4.4 TLS 1.3 (RFC 8446):**
  - **Ba chế độ trao đổi khóa:** (EC)DHE, PSK kết hợp (EC)DHE, và PSK thuần. TLS 1.3 **bỏ RSA tĩnh**.
  - **Bắt tay đầy đủ:**
    1. `ClientHello` có `key_share` chứa `g^a`.
    2. `ServerHello` có `key_share` chứa `g^b`.
    3. Hai bên đưa bí mật `g^(ab)` vào lịch trình khóa HKDF.
    4. `CertificateVerify` chứa **chữ ký** trên giá trị băm của bản ghi bắt tay, xác thực máy chủ và chống tấn công người đứng giữa.
  - **Bảo mật chuyển tiếp (forward secrecy):** khóa `a`, `b` dùng một lần rồi hủy, nên lộ khóa dài hạn về sau không giải mã được phiên cũ. RSA tĩnh không có tính chất này.
  - **RFC 7919 (`ffdhe2048`–`ffdhe8192`):** số nguyên tố an toàn cố định, `g = 2`, `p ≡ 7 (mod 8)`.
  - **Logjam (2015):** DH 512 bit đã bị phá trong thực tế. Vì vậy 512 bit của đề chỉ phù hợp cho học tập.

### Mục 5: Mô tả chương trình
Gồm bảng các tệp, cách biên dịch (hai cách), môi trường (Linux, glibc ≥ 2.25), mã thoát, bảng tham số, các hằng số `kSieveLimit = 10.000` (trong `prime.cpp`) và `MAX_GENERATOR_ATTEMPTS = 64`, kết quả mẫu với seed cố định, và bảng kiểm thử.

**Nguồn gốc các con số ở Bảng 9:** bộ kiểm thử `tests/` trong repo (**không nằm trong bài nộp**). Nó so kết quả của chương trình với Python, SymPy và `hashlib`:

| Phần | Số ca |
|---|---|
| Số lớn | 257.865 |
| Ngẫu nhiên | 214 |
| Nguyên tố | 628 (= 619 kiểm tra nguyên tố + 9 lần sinh số nguyên tố an toàn) |
| Diffie–Hellman | 135 |
| Toàn chương trình | 6 |

Lệnh chạy: `cd tests && make`. Nếu giảng viên hỏi "bộ kiểm thử đâu?", trả lời: bộ kiểm thử nằm trong repo của nhóm, không nằm trong cấu trúc nộp mà đề quy định, và có thể chạy demo nếu thầy muốn.

### Mục 6: Tự đánh giá
- **Bảng đối chiếu:** từng yêu cầu của đề với cách đáp ứng.
- **Ưu điểm:**
  - Đúng: đã kiểm chứng bằng cài đặt chuẩn và sanitizer.
  - An toàn: chọn `g` bậc `q`, kiểm tra giá trị công khai, lấy mẫu đều, seed từ `getrandom`.
  - Biên dịch sạch.
  - Nhanh ở 512 bit: trung bình 0,25 giây.
  - Tái lập được bằng `--seed`.
- **Hạn chế và hướng cải thiện:**
  - **Chậm ở 2048 bit:** trung bình khoảng 80 giây. Cải thiện: nhân Montgomery, sàng theo cửa sổ, Karatsuba.
  - **Chưa chống tấn công kênh kề:** thời gian lũy thừa phụ thuộc bit của số mũ. Cải thiện: thang Montgomery (Montgomery ladder).
  - **Khóa riêng chưa được xóa khỏi bộ nhớ.**
  - **Bộ sinh số ngẫu nhiên** chưa reseed và chưa chống truy ngược.
  - **Chỉ chạy trên Linux.**
  - **Không xác thực các bên,** nên không chống được tấn công người đứng giữa.

### Nguồn gốc số liệu thời gian (mục 1, 2)
Đo trên máy của bạn (AMD Ryzen AI 7 PRO 350, WSL2, g++ 16.2.0), bằng chương trình đo riêng, trên bản code đã khóa.

| Số bit | Số lần chạy | Thời gian sinh `p` trung bình |
|---|---|---|
| 512 | 30 | 0,25 s |
| 1024 | 10 | 4,7 s |
| 2048 | 4 | 79 s |

Ước lượng lý thuyết = số ứng viên qua sàng × thời gian một vòng Miller–Rabin, cho 0,18 / 4,3 / 114 giây, cùng bậc với số đo.

### Bảng phân công
- **Cao:** thiết kế cấu trúc và giao diện, `dh.cpp`, `main.cpp`, `Makefile`, bộ kiểm thử, viết báo cáo.
- **Long:** `BigInt`, lũy thừa mô-đun, mục 1.
- **Việt:** sinh số ngẫu nhiên, kiểm tra nguyên tố, sinh số nguyên tố an toàn.

---

## 6. Bài tập sửa code tại chỗ

Làm trên **bản sao** (ví dụ `cp -r project_01_source /tmp/thu && cd /tmp/thu`), không sửa bản nộp. Sau mỗi bài: `make && ./dh`. Tự làm trước, rồi mới mở đáp án.

### Bài 1. In thêm `q = (p−1)/2` sau dòng in `p`.
<details><summary>Đáp án</summary>

Trong `main.cpp`, ngay sau dòng 144:
```cpp
std::cout << "q = " << show((p - BigInt(1)) >> 1, opt.hex) << "\n";
```
</details>

### Bài 2. Đổi sang `g = 2` như chương trình mẫu của đề, chạy lại, và giải thích khi nào cách này làm lộ thông tin.
<details><summary>Đáp án</summary>

Thay dòng 142 bằng `const BigInt g(2);`.
- Chương trình vẫn chạy và vẫn in "Đúng", vì về mặt tính toán DH vẫn đúng.
- Nhưng `is_valid_public_value` có thể **từ chối `A`/`B`** khi `p ≡ 3 (mod 8)`.
  - Khi đó 2 có bậc `2q`, nên `A = 2^a` chỉ thuộc nhóm con bậc `q` khi `a` chẵn.
  - Chương trình chỉ chạy qua khi **cả `a` lẫn `b` đều chẵn** (khoảng 1/4 số lần); còn lại báo "giá trị công khai không hợp lệ".
  - Khi `p ≡ 7 (mod 8)` thì luôn chạy qua.
  - Đã chạy thử 60 seed: với `p ≡ 7`, chạy qua 30/30; với `p ≡ 3`, chạy qua 7/30.
- Để xem `p mod 8`, thêm: `std::cout << "p mod 8 = " << p.mod_small(8) << "\n";`.
- Giải thích: với `p ≡ 3 (mod 8)`, `A^q mod p = 1` khi và chỉ khi `a` chẵn, nên ai nhìn `A` cũng biết tính chẵn lẻ của `a`. Đây chính là rò rỉ mà kiểm tra giá trị công khai phát hiện ra.
</details>

### Bài 3. In thời gian của từng bước (sinh `g`, sinh khóa, tính `A`/`B`, tính bí mật).
<details><summary>Đáp án</summary>

Dùng cùng kiểu với dòng 139–141, ví dụ quanh bước tính `A`, `B`:
```cpp
auto t0 = std::chrono::steady_clock::now();
const BigInt A = modular_exponentiation(g, a, p);
const BigInt B = modular_exponentiation(g, b, p);
double ms = std::chrono::duration<double, std::milli>(std::chrono::steady_clock::now() - t0).count();
std::cout << "Tinh A, B mat " << ms << " ms\n";
```
Ở 512 bit, mỗi phép lũy thừa mô-đun mất khoảng 0,4 ms.
</details>

### Bài 4. Mô phỏng tấn công: Bob gửi `B = p − 1`. Chương trình phản ứng ra sao?
<details><summary>Đáp án</summary>

Thay dòng 157 bằng `const BigInt B = p - BigInt(1);`.
- Kết quả: dòng 162 phát hiện `B` không hợp lệ, in "Lỗi: giá trị công khai nhận được không hợp lệ", thoát mã 1.
- Nếu bỏ kiểm tra thì bí mật của Alice là `(p−1)^a`, tức 1 nếu `a` chẵn và `p−1` nếu `a` lẻ, nên kẻ tấn công đoán được.
</details>

### Bài 5. Nếu `A == 1` (xảy ra khi `a = q`) thì sinh lại khóa, thay vì báo lỗi.
<details><summary>Đáp án</summary>

Thay dòng 148 và 156 bằng vòng lặp:
```cpp
BigInt a, A;
do {
    a = generate_private_key(&ctx, p);
    A = modular_exponentiation(g, a, p);
} while (A == BigInt(1));
```
Lưu ý phải bỏ khai báo `const` cũ của `a` và `A`. Làm tương tự cho `b`, `B`. Xác suất `A = 1` chỉ khoảng `2^-511`.
</details>

### Bài 6. Đổi số bit mặc định thành 1024 và số vòng Miller–Rabin mặc định thành 20.
<details><summary>Đáp án</summary>

Sửa `struct Options`: dòng 32 thành `size_t bits = 1024;`, dòng 33 thành `int rounds = 20;`. Xác suất sai lúc này không quá `4^-20 = 2^-40`. Nên sửa cả chữ "(mặc định 512)" và "(mặc định 40)" trong `print_usage`.
</details>

### Bài 7. In ký hiệu Legendre của 2 theo `p` (2 có phải thặng dư bậc hai không).
<details><summary>Đáp án</summary>

Thêm sau khi có `p`:
```cpp
const BigInt q = (p - BigInt(1)) >> 1;
const BigInt leg = modular_exponentiation(BigInt(2), q, p);
std::cout << "(2/p) = " << (leg == BigInt(1) ? "1 (2 la thang du bac hai)" : "-1 (2 khong la thang du bac hai)") << "\n";
std::cout << "p mod 8 = " << p.mod_small(8) << "\n";
```
Kết quả: `p mod 8 = 7` thì `(2/p) = 1`; `p mod 8 = 3` thì `(2/p) = −1`. Đây là tiêu chuẩn Euler: `(a/p) ≡ a^((p−1)/2) (mod p)`.
</details>

---

## 7. Câu hỏi vấn đáp dự kiến

### Về phần của bạn
1. **Vì sao `g = h²` có bậc `q`?** Xem phần 2, chứng minh 5 bước: Lagrange, Fermat nhỏ, `x² = 1` chỉ có nghiệm ±1.
2. **Vì sao không dùng `g = 2`?** Rò rỉ tính chẵn lẻ của khóa khi `p ≡ 3 (mod 8)`.
3. **Vì sao kiểm tra `2 ≤ Y ≤ p−2` và `Y^q ≡ 1`?** Chặn bí mật bị ép thành 0, 1, ±1, và chặn rò rỉ tính chẵn lẻ qua phần tử bậc `2q`.
4. **Vì sao cần số nguyên tố an toàn?** Pohlig–Hellman: bậc nhóm `p − 1 = 2q` có thừa số nguyên tố lớn `q`.
5. **Kẻ nghe lén thấy gì, có tính được bí mật không?** Thấy `p, g, A, B`; muốn tính được phải giải logarit rời rạc hoặc CDH, chưa có thuật toán hiệu quả.
6. **Chương trình có chống tấn công người đứng giữa không?** Không. Cần xác thực, như chữ ký số trong `CertificateVerify` của TLS 1.3.
7. **Vì sao khóa riêng trong `[2, p−2]`? Không gian khóa thực?** Đề yêu cầu; bỏ 0, 1, `p−1` vì cho `A` tầm thường; không gian thực khoảng `q`.
8. **`--seed` dùng làm gì? Có an toàn không?** Để kiểm thử lặp lại được. Không an toàn, vì seed công khai thì mọi khóa đoán được.
9. **Mã thoát 0, 1, 2 nghĩa là gì?** Khớp; lỗi hoặc không khớp; tham số sai.
10. **Vì sao có `prng_lib.cpp`? Vì sao không chạy trên Windows?** Xem phần 4.
11. **Vì sao 512 bit không an toàn trong thực tế?** Logjam; thực tế cần từ 2048 bit, như các nhóm RFC 7919.
12. **Forward secrecy là gì?** Khóa phiên tạm thời bị hủy, nên lộ khóa dài hạn về sau không giải mã được phiên cũ.

### Về toàn chương trình (ai cũng có thể bị hỏi)
13. **Chạy demo và giải thích từng dòng in ra.**
14. **Đổi số bit thì cần làm gì?** Dùng `--bits N`, hoặc sửa hằng số trong `main.cpp`.
15. **Vì sao 2048 bit chậm thế?** Số ứng viên tăng theo `(ln p)²`, và mỗi vòng Miller–Rabin tăng theo `n³`. Gấp đôi số bit thì thời gian tăng khoảng 20 lần.
16. **Nếu được hỏi có dùng công cụ AI không:** trả lời **trung thực**. Đề không cấm. Điều giảng viên cần là bạn hiểu và giải thích được từng dòng, và tài liệu này để chuẩn bị đúng điều đó.

---

## 8. Phần của Long và Việt: những ý phải nắm

### `BigInt` (Long)
- **Biểu diễn:** số được lưu theo cơ số `2^32`, mỗi chữ số là một `uint32_t` (gọi là limb), limb thấp đứng trước; số 0 là vector rỗng. Dùng `uint64_t` để chứa tích hai limb mà không tràn.
- **Phép chia Knuth D:**
  1. Chuẩn hóa: dịch cả hai số để bit cao nhất của mẫu bằng 1, giúp ước lượng chính xác.
  2. Ước lượng chữ số thương `q̂` từ hai limb cao, rồi hiệu chỉnh.
  3. Nhân-trừ.
  4. Nếu kết quả âm thì cộng trả (bước D6, hiếm gặp).
  5. Dịch phần dư về lại.
- **Lũy thừa mô-đun:** bình phương và nhân, duyệt bit của số mũ từ thấp lên cao; tối đa `2·(số bit của mũ)` phép nhân mô-đun.

### Số ngẫu nhiên và số nguyên tố (Việt)
- **Bộ sinh số ngẫu nhiên:**
  - Dùng SHAKE128 (thư viện của giảng viên), seed 32 byte từ `getrandom`, xóa seed sau khi dùng.
  - `random_range` lấy mẫu loại bỏ: sinh `x` có đủ số bit, nếu `x` vượt khoảng thì sinh lại. Kết quả đều, trung bình dưới 2 lần sinh. Dùng `x % m` thì lệch.
- **Miller–Rabin:**
  - Viết `n − 1 = 2^s·d`. Nếu `a^d ≢ 1` và không có `r < s` nào cho `a^(2^r·d) ≡ −1` thì `n` chắc chắn là hợp số.
  - Mỗi hợp số có tối đa 1/4 cơ số "nói dối", nên `k` vòng thì xác suất sai `≤ 4^-k`; mặc định 40 vòng cho `2^-80`.
- **Sinh số nguyên tố an toàn:**
  - Chọn `q` ngẫu nhiên đủ số bit và lẻ.
  - Sàng: loại nếu số nguyên tố nhỏ `r ≤ 10.000` chia hết `q` hoặc `2q+1`. Điều kiện sau ⇔ `2(q mod r) + 1 ≡ 0 (mod r)`.
  - Chạy 1 vòng Miller–Rabin trên `q` rồi `p`, sau đó 40 vòng.
  - Sàng loại khoảng 99% ứng viên.
- **Fermat không đủ** vì có số Carmichael (561 = 3·11·17).

---

## 9. Kịch bản quay video demo

**Yêu cầu của giảng viên:** 1–2 phút, chạy source code, **bắt đầu từ bước tải source code trực tiếp từ Moodle**.

### Chuẩn bị
- **Công cụ quay:** OBS Studio, hoặc Xbox Game Bar (`Win + Alt + R` để bắt đầu/dừng quay). Game Bar chỉ quay một cửa sổ; nếu cần chuyển giữa trình duyệt và terminal thì dùng OBS quay toàn màn hình.
- **Terminal:** tăng cỡ chữ (`Ctrl` + `+`), nền tối chữ sáng, cửa sổ đủ rộng để dòng số không bị ngắt quá nhiều.
- **Trình duyệt:** đăng nhập Moodle sẵn, mở trang bài nộp.
- **Thư mục tải về:** xóa bản tải cũ để video quay đúng từ đầu.

### Các bước quay (khoảng 90 giây)
| Thời điểm | Thao tác | Lời nói gợi ý |
|---|---|---|
| 0:00–0:15 | Trên Moodle, bấm tải file `24120026-24120088-24120155.zip` của bài nộp | "Nhóm tải bài đã nộp trực tiếp từ Moodle." |
| 0:15–0:30 | Mở terminal WSL, giải nén và vào thư mục: `cd /mnt/c/Users/<tên>/Downloads && unzip 24120026-24120088-24120155.zip -d bai-nop && cd bai-nop/project_01_source && ls` | "Bài gồm mã nguồn, Makefile và thư viện của giảng viên." |
| 0:30–0:45 | `make` | "Biên dịch bằng make, chuẩn C++14, không có cảnh báo." |
| 0:45–1:05 | `./dh` | "Sinh số nguyên tố an toàn 512 bit, phần tử sinh, khóa của Alice và Bob; hai bí mật chung trùng nhau." |
| 1:05–1:25 | `./dh --bits 1024 --hex` | "Đổi độ dài lên 1024 bit bằng tham số --bits." |
| 1:25–1:40 | `./dh --bits 300` | "Tham số không hợp lệ được báo lỗi kèm khoảng cho phép." |

Có thể thêm `sha256sum 24120026-24120088-24120155.zip` ngay sau khi tải, để chứng minh đúng bản đã nộp (mã ở `nop-bai/README.md`).

**Lưu ý:** `./dh --bits 1024` có lần mất hơn 10 giây. Nếu muốn video gọn, dùng `./dh --seed 4c616230312d4448 --hex` để kết quả ổn định, hoặc chạy thử trước vài lần.

---

## 10. Checklist ngày vấn đáp

- [ ] Đổi tên Discord: `[Nhóm X] - Phan Chí Cao` (thay X bằng số nhóm trong file Excel)
- [ ] Vào sảnh chờ **trước giờ của nhóm 30 phút**; nhắc Long và Việt
- [ ] Mở sẵn:
  - [ ] terminal WSL ở thư mục bài tải từ Moodle, đã chạy `make`
  - [ ] PDF báo cáo
  - [ ] video demo
  - [ ] VS Code mở thư mục mã nguồn (để sửa code tại chỗ nếu được yêu cầu)
- [ ] Kiểm tra mic và chia sẻ màn hình
- [ ] Giữ bình tĩnh: chưa chắc thì nói cách mình suy luận, đừng đoán bừa
