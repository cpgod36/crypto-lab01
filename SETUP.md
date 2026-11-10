# Hướng dẫn cho thành viên nhóm

Tài liệu này giúp bạn cài đặt và làm việc trên repo Lab 01 (số nguyên tố an toàn và trao đổi khóa Diffie-Hellman). Đề bài nằm ở [Lab01.md](Lab01.md), bản gốc là [Lab01.pdf](Lab01.pdf). Tài liệu giảng viên cấp thêm nằm trong [docs/](docs/).

## Ai làm gì

| Thành viên | MSSV | Nhánh | Phần code | Phần báo cáo |
|---|---|---|---|---|
| Võ Phùng Nhật Long | 24120088 | `bigint` | `BigInt`, `modular_exponentiation` | Mục 1. Hệ thống số lớn |
| Trần Nam Việt | 24120155 | `prime-rng` | Miller-Rabin, `generate_safe_prime`, bọc thư viện PRNG của giảng viên | Mục 2. Kiểm tra nguyên tố, mục 3. Số ngẫu nhiên (điểm cộng) |
| Phan Chí Cao (lead) | 24120026 | `dh-main` | `generate_private_key`, chọn `g`, `main`, `Makefile`, ghép và kiểm thử | Mục 4, 5, 6; ghép báo cáo; đóng gói zip |

## Tài liệu giảng viên cấp thêm

- **[docs/prng_sample/](docs/prng_sample/)**: thư viện sinh số giả ngẫu nhiên dựa trên SHAKE128, cùng các file mẫu `uint512_t` và tên hàm Diffie-Hellman. Nhóm dùng thư viện này cho phần số ngẫu nhiên. File chạy `bin/prng` không được đưa vào repo.
- **[docs/pseudocode-modular-operation.pdf](docs/pseudocode-modular-operation.pdf)**: mã giả cho `mod`, `AddMod`, `MultMod`, `ExpMod`. Vòng lặp của `mod` trong file này viết ngược chiều; chi tiết ở [AGENT.md](AGENT.md).

## Cài đặt

Thư viện của giảng viên chỉ chạy trên Linux/macOS, vì dùng `getrandom` qua `<sys/random.h>`. Người chấm nhiều khả năng cũng dùng Linux, nên **cả nhóm build và test trên Linux hoặc WSL**.

1. **Trên Windows, cài WSL** (Ubuntu hoặc bản tương tự) bằng lệnh `wsl --install` trong PowerShell quyền admin. Từ đây, mọi lệnh đều chạy trong WSL.
2. **Cài công cụ trong Linux/WSL:**

   ```bash
   sudo apt update
   sudo apt install g++ make git python3 python3-pip
   pip install sympy
   ```

   Nếu `pip` báo lỗi "externally-managed-environment", dùng `sudo apt install python3-sympy` thay thế.
3. **Gửi username GitHub cho Cao** để được mời vào repo, rồi chấp nhận lời mời.
4. **Tải repo về và khai báo tên của bạn.** Nên clone vào thư mục trong Linux (ví dụ `~/`) thay vì `/mnt/c/...` để build nhanh hơn.

   ```bash
   git clone https://github.com/cpgod36/crypto-lab01.git
   cd crypto-lab01
   git config user.name "Tên của bạn"
   git config user.email "email-github-của-bạn"
   ```

5. **Tạo nhánh của bạn**, thay `<nhánh>` bằng tên trong bảng trên:

   ```bash
   git switch -c <nhánh>
   git push -u origin <nhánh>
   ```

## Quy trình hằng ngày

1. **Lấy code mới trước khi làm:**

   ```bash
   git switch <nhánh>
   git pull
   git merge origin/main
   ```

2. **Chỉ sửa phần của bạn.** Cần đổi phần của người khác thì nhắn người đó trước. Không sửa thư viện của giảng viên.
3. **Biên dịch thử trước khi commit** (xem mục tiếp theo). Code không biên dịch được thì không đưa lên `main`.
4. **Commit nhỏ và ghi rõ đã làm gì:**

   ```bash
   git add <các-file-đã-sửa>
   git commit -m "bigint: them phep chia Knuth D"
   git push
   ```

5. **Tạo pull request vào `main`** khi xong một phần chạy được. Cần ít nhất một thành viên khác xem qua, sau đó Cao merge.

Không commit thẳng lên `main`. GitHub không tự chặn việc này trên repo private miễn phí, nên cả nhóm cần tự giữ quy tắc.

## Biên dịch và kiểm thử

Toàn bộ mã nguồn nằm trong `project_01_source/`, gồm cả thư viện của giảng viên mà Cao sẽ chép vào `lib/`. Khi đã có `Makefile`:

```bash
cd project_01_source
make
./dh
```

Lệnh `g++` đầy đủ nằm trong [AGENT.md](AGENT.md). Trước khi có `Makefile`, mỗi người tự biên dịch phần của mình kèm một hàm `main` thử nghiệm riêng, nhưng không commit hàm đó.

Kiểm thử đối chiếu nằm trong `tests/`. Bộ này **hiện chưa chạy được**: Cao cần cập nhật nó theo giao diện mới và thay phần ChaCha20 bằng đối chiếu với `hashlib.shake_128`.

## Thứ tự làm

1. **Long và Việt chốt giao diện `BigInt`** dựa trên đề xuất trong [AGENT.md](AGENT.md). Long merge sớm một bản khung để hai bạn còn lại có thể biên dịch.
2. **Cao dựng khung build:** chép thư viện vào `project_01_source/lib/`, viết `Makefile`, cập nhật `tests/`.
3. **Mỗi người làm phần của mình.** Khi `BigInt` chưa xong, có thể tạm thử logic bằng số nhỏ.
4. **Cao ghép và chạy toàn bộ kiểm thử.**
5. **Mỗi người viết phần báo cáo của mình** thành một file `.md` trong `report_src/`, gồm cả số liệu đo được. Cao ghép lại thành PDF.
6. **Cao đóng gói và nộp** theo danh sách kiểm tra dưới đây.

## Làm việc với agent

Agent không phải lúc nào cũng tự đọc [AGENT.md](AGENT.md). Hãy mở đầu mỗi phiên bằng câu sau:

> Đọc AGENT.md trước. Mình là `<tên>`, đang làm phần `<phần việc>` trên nhánh `<nhánh>`.

Dù agent viết phần nào, bạn vẫn là người chịu trách nhiệm về phần đó. Hãy đọc và chạy thử code, và bảo đảm tự giải thích được.

## Danh sách kiểm tra trước khi nộp

- [ ] Từ một bản clone mới của `main` trên Linux, `make` biên dịch được và không có cảnh báo.
- [ ] Chạy không tham số sinh được `p` 512 bit, và hai bí mật chung trùng nhau.
- [ ] Kiểm thử đối chiếu đạt, không có ca sai.
- [ ] Báo cáo có đủ 6 mục của đề, gồm cả mục 3 (điểm cộng), có lệnh build và cách chạy, và có tên cùng MSSV của cả 3 người.
- [ ] File nộp đúng tên và đúng cấu trúc. `project_01_source/` chứa mọi file cần để build (`.cpp`, `.h`, `.c`, `Makefile`). Không đưa vào `.gitkeep`, file build, `tests/`, `report_src/`, `docs/`:

  ```text
  24120026-24120088-24120155.zip
  ├── project_01_source
  │   ├── *.cpp, *.h, Makefile
  │   └── lib/fips202/...
  └── project_01_report
      └── *.pdf
  ```

## Việc cần xác nhận

Nhóm đã quyết định không hỏi giảng viên, và nộp nhiều file. Cao kiểm tra các việc còn lại:

- [ ] **Hạn nộp:** đề chỉ ghi 2 tuần kể từ lúc đăng. Xem ngày cụ thể trên trang môn học.
- [ ] **Phiên bản đề:** PDF được tạo ngày 30/10/2025, cần xác nhận đây là đề của năm nay.
- [ ] **Thứ tự MSSV trong tên file:** đề yêu cầu theo danh sách lớp. Tên trên đang xếp theo MSSV tăng dần, cần đối chiếu lại.
- [ ] **Quy định về AI:** đề không nhắc đến việc này. Kiểm tra quy định của môn để biết có cần khai báo trong báo cáo không.
