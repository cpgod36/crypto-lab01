# Mục 1. Hệ thống xử lý số lớn (BigInt)

**Tác giả:** Võ Phùng Nhật Long — MSSV 24120088  
**File cài đặt:** `project_01_source/bigint.cpp`

---

## 1.1. Đặt vấn đề

Bài tập yêu cầu làm việc với các số nguyên tố `p` có kích thước tối thiểu **512 bit** — lớn hơn nhiều so với giới hạn của kiểu `uint64_t` (64 bit) của C++. Do đó cần tự xây dựng một hệ thống số lớn (Big Integer) từ đầu, không dùng thư viện ngoài (như GMP, OpenSSL hay Boost).

---

## 1.2. Kiến trúc biểu diễn dữ liệu

### Cơ sở (Base)

Số nguyên lớn được biểu diễn theo **cơ số $2^{32}$** (Base-$2^{32}$), tức mỗi "chữ số" là một số nguyên 32-bit không dấu (`uint32_t`). Cách này phù hợp với kiến trúc CPU 64-bit hiện đại: khi nhân hai limb 32-bit, tích 64-bit vừa đủ chứa trong một thanh ghi `uint64_t` mà không bị tràn.

### Thứ tự lưu trữ (Little-Endian)

Các "chữ số" (limb) được lưu trong mảng `std::vector<uint32_t> limbs` theo thứ tự **little-endian**: `limbs[0]` chứa 32 bit thấp nhất, `limbs.back()` chứa 32 bit cao nhất.

**Ví dụ:** Số `0x1234567890ABCDEF` (64 bit) được lưu là:
- `limbs[0] = 0x90ABCDEF`
- `limbs[1] = 0x12345678`

Thứ tự này giúp các vòng lặp số học (cộng, trừ, nhân, chia) chạy từ chỉ số 0 tăng dần một cách tự nhiên.

### Biểu diễn số 0

Số 0 được biểu diễn bằng mảng `limbs` **rỗng** (`limbs.empty() == true`). Hàm `trim()` tự động xóa các limb số 0 dư thừa ở đầu mảng (high-order zeros) sau mỗi phép toán.

---

## 1.3. Các phép toán và thuật toán

### Cộng (`+`)

Duyệt song song hai mảng limb từ thấp đến cao, cộng từng cặp limb kèm bit nhớ (carry):

$$\text{sum}_i = a_i + b_i + \text{carry}_{i-1}$$

Carry chứa bit thứ 33 trở lên của kết quả, được tính bằng `sum >> 32`. Độ phức tạp: $O(n)$ với $n$ là số limb.

### Trừ (`-`)

Duyệt từ thấp đến cao, trừ từng cặp limb kèm bit mượn (borrow):

$$\text{diff}_i = a_i - b_i - \text{borrow}_{i-1}$$

Nếu `diff < 0`, cộng thêm $2^{32}$ và đặt `borrow = 1` cho bước tiếp theo. **Quy định:** Nếu $a < b$ (kết quả âm), hàm ném `std::invalid_argument` vì hệ thống này chỉ làm việc với số nguyên không âm. Độ phức tạp: $O(n)$.

### Dịch bit trái/phải (`<<`, `>>`)

Tách dịch chuyển thành 2 phần:
- **Dịch limb** (`limb_shift = shift / 32`): sao chép toàn bộ khối limb, nhanh.
- **Dịch bit trong limb** (`bit_shift = shift % 32`): dùng phép `<<` và `>>` 32-bit trên từng limb, kèm carry bit giữa các limb.

Độ phức tạp: $O(n)$.

### Nhân (`*`)

Sử dụng thuật toán nhân trường học (schoolbook multiplication) $O(n \cdot m)$:

$$\text{result}[i+j] \mathrel{+}= \text{limbs}_a[i] \times \text{limbs}_b[j]$$

Mỗi phép nhân `uint32_t × uint32_t` cho kết quả `uint64_t`, cộng với giá trị hiện tại và carry. Kết quả có tối đa $n + m$ limb.

### Chia và lấy dư (`/`, `%`) — Thuật toán Knuth D

Đây là phần phức tạp nhất, cài đặt theo **Knuth Algorithm D** (*The Art of Computer Programming, Vol. 2, Section 4.3.1*).

Các bước chính:

**D1 — Chuẩn hóa (Normalize):** Nhân cả tử và mẫu với hệ số $d = 2^k$ sao cho limb cao nhất của mẫu $\geq 2^{31}$ (bit cao nhất bằng 1). Điều này giúp ước lượng thương số $\hat{q}$ chính xác hơn.

**D2-D3 — Ước lượng thương số $\hat{q}$:** Với mỗi bước chia, ước lượng:

$$\hat{q} = \left\lfloor \frac{u_{j+n} \cdot 2^{32} + u_{j+n-1}}{v_{n-1}} \right\rfloor$$

Sau đó tinh chỉnh bằng cách giảm $\hat{q}$ nếu $\hat{q} \cdot v_{n-2} > r_{hat} \cdot 2^{32} + u_{j+n-2}$. Điều chỉnh này đảm bảo $\hat{q}$ chênh lệch so với thương đúng không quá 1.

**D4 — Nhân và trừ:** Trừ `qhat × v` khỏi `u[j..j+n]`.

**D5-D6 — Kiểm tra và cộng trả (Add back):** Trường hợp hiếm (xác suất khoảng $2/2^{32}$) khi $\hat{q}$ bị ước lượng quá một đơn vị, gây ra kết quả âm. Khi đó giảm $\hat{q}$ đi 1 và cộng lại `v` vào `u[j..j+n]`. **Bước D6 này phải được cài đặt chính xác** vì nếu bỏ qua sẽ gây ra kết quả sai ở một số ca rất hiếm.

**D8 — Khử chuẩn hóa:** Dịch phải số dư $d$ bit để khử hệ số nhân từ bước D1.

Độ phức tạp: $O(n \cdot m)$ với $m$ limb của tử và $n$ limb của mẫu.

### Hàm `mod_small(uint32_t divisor)`

Tính `BigInt % divisor` (mẫu 32-bit) bằng cách duyệt từng limb từ cao xuống thấp:

```
rem = ((rem << 32) | limbs[i]) % divisor
```

Dùng kiểu `uint64_t` để tránh tràn. Độ phức tạp $O(n)$, nhanh hơn nhiều so với chia hai số BigInt. Hàm này được dùng trong Miller-Rabin để sàng lọc ước số nhỏ.

### Chuyển đổi thập phân (`from_decimal`, `to_decimal`)

- **`from_decimal`:** Đọc chuỗi thập phân theo từng khối 9 chữ số (vì $10^9 < 2^{32}$), nhân luỹ tiến với $10^9$ và cộng dồn.
- **`to_decimal`:** Lấy dư liên tiếp chia cho $10^9$ để lấy từng khối 9 chữ số thập phân, gộp lại thành chuỗi.

---

## 1.4. Lũy thừa mô-đun

### Hàm `modular_exponentiation_binary` — Square-and-Multiply

Sử dụng thuật toán **bình phương liên tiếp (Square-and-Multiply)**, còn gọi là thuật toán **"Right-to-Left Binary"**:

```
result = 1
base = base % mod
while exponent > 0:
    if exponent là số lẻ:
        result = (result × base) % mod
    base = (base × base) % mod
    exponent >>= 1
```

Số phép nhân mô-đun tối đa là $2 \cdot \lfloor \log_2 e \rfloor$ với $e$ là số mũ. Với mũ 512 bit, số phép nhân không vượt quá $2 \times 512 = 1024$ phép.

**Lưu ý quan trọng — Trường hợp biên $x^0 \bmod 1 = 0$:**  
Code mẫu trong đề khởi tạo `result = 1`, dẫn đến trả về 1 khi `mod = 1` (sai về mặt toán học vì mọi số mod 1 đều bằng 0). Hàm này xử lý bằng cách kiểm tra `mod == 1` và trả về 0 ngay lập tức.

### Hàm `modular_exponentiation` — Phiên bản hiện tại

Hiện tại gọi lại `modular_exponentiation_binary`. Có thể tối ưu sau bằng **Montgomery Multiplication** để tăng tốc trên mô-đun lẻ (phù hợp vì $p$ là số nguyên tố, tức luôn lẻ).

---

## 1.5. Kết quả kiểm thử

### Kiểm thử đơn vị (Unit Tests)

Đã kiểm thử thủ công các trường hợp đặc biệt:
- `BigInt(0)` là zero, `BigInt(1)` là số lẻ, `bit_length` đúng.
- Phép cộng vượt limb: `0xFFFFFFFFFFFFFFFF + 1 = 0x10000000000000000` ✅
- Phép trừ âm ném exception ✅
- Dịch bit 70 vị trí và khôi phục lại ✅
- Bước D6 Knuth D (test case từ AGENT.md): `u = {0, 0, 0x80000000, 0x7FFFFFFF}`, `v = {1, 0, 0x80000000}` → `q × v + r = u` ✅
- `x^0 mod 1 = 0` ✅

### Kiểm thử đối chiếu với Python (Differential Testing)

Chạy **61.305 trường hợp ngẫu nhiên** so sánh kết quả với Python (bao gồm 5.000 ca chia đặc biệt kích hoạt bước D6):

| Phép toán | Số ca kiểm thử | Kết quả |
|---|---|---|
| Cộng, Trừ, Nhân | 15.000 | ✅ 0 lỗi |
| Chia, Lấy dư | 15.000 + 10.000 ca đặc biệt | ✅ 0 lỗi |
| Dịch bit | 10.000 | ✅ 0 lỗi |
| Chuyển đổi Hex/Dec | 10.000 | ✅ 0 lỗi |
| Lũy thừa mô-đun | 1.305 | ✅ 0 lỗi |
| **Tổng** | **61.305** | **✅ 0 lỗi** |

---

## 1.6. Số liệu đo hiệu năng (Benchmark)

Môi trường đo: Windows, g++ 13.2.0 (MSYS2), cờ `-O2`, CPU thực hiện đo.  
Mỗi phép toán đo nhiều lần và lấy giá trị trung bình.

| Phép toán | 512 bit | 1024 bit | 2048 bit |
|---|---|---|---|
| Cộng (`+`) | 144 ns | 165 ns | 217 ns |
| Trừ (`-`) | 89 ns | 238 ns | 239 ns |
| Nhân (`*`) | 895 ns | 793 ns | 3.218 ns |
| Chia (`/`) | 974 ns | 343 ns | 382 ns |
| Lấy dư (`%`) | 371 ns | 341 ns | 557 ns |
| Dịch trái (`<<`) | 107 ns | 69 ns | 114 ns |
| Dịch phải (`>>`) | 81 ns | 73 ns | 127 ns |
| Lũy thừa mô-đun (`modpow`, mũ 512 bit) | 1,41 ms | 3,28 ms | 7,69 ms |

*(ns = nanosecond, ms = millisecond)*

---

## 1.7. Phân tích ưu và nhược điểm

### Ưu điểm

- **Tính đúng đắn cao:** Đã vượt qua 61.305 ca kiểm thử đối chiếu với Python, kể cả các ca biên hiếm (bước D6 Knuth D).
- **Khả chuyển tốt:** Chỉ dùng C++14 và thư viện chuẩn, không phụ thuộc platform hay thư viện ngoài. Biên dịch sạch với `-Wall -Wextra -pedantic`.
- **Đơn giản, dễ hiểu:** Mỗi thuật toán cài đặt trực tiếp từ định nghĩa toán học, dễ kiểm chứng.

### Nhược điểm và hướng cải thiện

1. **Nhân chậm ở số lớn:** Thuật toán nhân trường học có độ phức tạp $O(n^2)$. Với số 2048 bit, mỗi phép nhân mất ~3.218 ns. Có thể cải thiện bằng **Karatsuba** ($O(n^{1.585})$) hoặc **Toom-Cook** cho số rất lớn.

2. **Lũy thừa mô-đun chưa tối ưu:** `modular_exponentiation` hiện tại gọi lại bản `binary` (Square-and-Multiply cơ bản). Việc áp dụng **Montgomery Multiplication** sẽ loại bỏ phép chia đắt tiền trong mỗi bước giảm mô-đun, tăng tốc đáng kể.

3. **`to_decimal` chậm:** Thuật toán chia liên tiếp cho $10^9$ có độ phức tạp $O(n^2)$ (mỗi bước chia mất $O(n)$, cần $O(n)$ bước). Với số rất lớn có thể dùng phương pháp chia đôi đệ quy.

4. **Không hỗ trợ số âm:** Thiết kế hiện tại chỉ dành cho số nguyên không âm, phù hợp với yêu cầu của bài tập.

