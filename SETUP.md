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

Khung mã nguồn đã dựng sẵn trong `project_01_source/`:

| Tệp | Người viết | Ghi chú |
|---|---|---|
| `bigint.h`, `bigint.cpp` | Long | Số lớn, lũy thừa mô-đun |
| `random.h`, `random.cpp` | Việt | Bọc PRNG của giảng viên |
| `prime.h`, `prime.cpp` | Việt | Miller-Rabin, sinh số nguyên tố an toàn |
| `dh.h`, `dh.cpp` | Cao | Phần tử sinh, khóa riêng, kiểm tra giá trị công khai |
| `main.cpp` | Cao | Luồng Diffie-Hellman, đã viết xong |
| `Makefile` | Cao | |
| `lib/fips202/` | Giảng viên | Không sửa |

Các tệp `.h` đã khai báo đủ hàm, và đó là giao diện chung của cả nhóm. Các tệp `.cpp` hiện chỉ có hàm rỗng, gọi tới sẽ báo `chua cai dat: <tên hàm>`. **Việc của bạn là thay các hàm rỗng trong tệp của mình bằng phần cài đặt thật, giữ nguyên chữ ký hàm.**

**Biên dịch và chạy** (trên Linux/WSL):

```bash
cd project_01_source
make
./dh                # hoặc ./dh --help để xem các tùy chọn
```

**Kiểm thử** (cần Python 3 và `sympy`):

```bash
cd tests
make
```

Lệnh này build và đối chiếu chương trình với Python và `sympy`, rồi in kết quả theo từng phần: Số lớn (Long), Ngẫu nhiên và Nguyên tố (Việt), Diffie-Hellman và Đầu cuối (Cao). Mỗi người xem phần của mình để biết đã đúng chưa; phần nào dựa trên phần chưa làm xong thì sẽ báo lỗi theo. Bộ kiểm thử đã được thử với một bản cài đặt tham chiếu đúng: đạt tất cả, chạy khoảng 15 giây.

## Lịch làm việc

**Hạn nộp: 7:00 sáng thứ Ba 17/11/2026.** Nhóm tự đặt hạn nộp là **22:00 tối thứ Hai 16/11** để còn thời gian xử lý sự cố.

| Ngày | Long | Việt | Cao |
|---|---|---|---|
| **T4 11/11** | Sửa PR #1 theo review | Viết `random.h/.cpp` bọc PRNG, dựa trên nhánh `bigint` | Chép thư viện vào `lib/`, viết `Makefile`, cập nhật `tests/` sang giao diện mới |
| **T5 12/11** | Hoàn tất PR #1 (Cao merge); đo lại hiệu năng trên Linux | Miller-Rabin; bắt đầu viết báo cáo mục 3 (điểm cộng) | `main.cpp`: chọn `g`, `generate_private_key`, luồng Diffie-Hellman |
| **T6 13/11** | Chuyển báo cáo mục 1 sang LaTeX; commit script test | `generate_safe_prime` và sàng; mở PR | Chạy kiểm thử đối chiếu; viết báo cáo mục 4 |
| **T7 14/11** | Review PR của Việt | Sửa theo review; viết báo cáo mục 2 | Ghép toàn bộ, kiểm thử đầu cuối trên Linux. **Khóa code cuối ngày** |
| **CN 15/11** | Rà lại báo cáo | Hoàn tất mục 2 và 3 | Đo hiệu năng trên code cuối; viết mục 5 và 6 |
| **T2 16/11** | Đọc chéo bản PDF | Đọc chéo bản PDF | Ghép thành PDF, chạy danh sách kiểm tra, đóng gói zip, **nộp trước 22:00** |

Nguyên tắc chung:

- **Không chờ nhau.** Giao diện `BigInt` gần như đã cố định, nên Việt và Cao có thể tạo nhánh từ `origin/bigint` ngay. Khi PR #1 vào `main` thì merge `main` vào nhánh của mình.
- **Viết lý thuyết sớm.** Phần lý thuyết của báo cáo (mục 2, 3, 4) không phụ thuộc vào code, nên viết song song từ đầu.
- **Khóa code từ tối thứ Bảy.** Sau đó chỉ sửa lỗi, không thêm tính năng, để số liệu trong báo cáo khớp với code nộp.
- **Ưu tiên khi thiếu thời gian:** chương trình chạy đúng trên Linux, rồi báo cáo đủ 6 mục, rồi mục 3 (điểm cộng), cuối cùng mới đến tối ưu.

## Viết báo cáo

Báo cáo viết bằng LaTeX trong `report_src/`, theo template báo cáo của khoa. Hướng dẫn và cách sửa lỗi thường gặp nằm trong [report_src/README.md](report_src/README.md).

1. **Cài LaTeX.**
   - **Trên Windows:** dùng [MiKTeX](https://miktex.org/); phần này không cần WSL. MiKTeX tự tải các gói còn thiếu ở lần biên dịch đầu.
   - **Biên dịch:** cài extension **LaTeX Workshop** trong VS Code, rồi mở thư mục `report_src/`. Mỗi lần lưu, file sẽ tự biên dịch.
2. **Mỗi người chỉ sửa file phần của mình** trong `report_src/sections/`:

   | Tệp | Mục của đề | Người viết |
   |---|---|---|
   | `01_so_lon.tex` | 2.5.1 Hệ thống xử lý số lớn | Long |
   | `02_kiem_tra_nguyen_to.tex` | 2.5.2 Kiểm tra số nguyên tố | Việt |
   | `03_so_ngau_nhien.tex` | 2.5.3 Số ngẫu nhiên (điểm cộng) | Việt |
   | `04_diffie_hellman.tex` | 2.5.4 Diffie-Hellman và ứng dụng | Cao |
   | `05_mo_ta_chuong_trinh.tex` | 2.5.5 Mô tả chương trình | Cao |
   | `06_tu_danh_gia.tex` | 2.5.6 Tự đánh giá | Cao |
   | `phan_cong.tex`, `main.tex` | Phân công, trang bìa | Cao |

3. **Thêm tài liệu tham khảo** vào khối có tên mình trong `sections/tailieu.tex`, rồi trích dẫn bằng `\cite{...}`.
4. **Muốn xem cách trình bày bảng, hình, công thức hay sơ đồ** thì chép mẫu từ `sections/vi_du.tex`. File này không được đưa vào báo cáo.
5. **Biên dịch thử trước khi commit.** Không commit `main.pdf`; bản PDF nộp sẽ do Cao đặt vào `project_01_report/`.

Một số lưu ý về nội dung, theo gợi ý của template:

- Báo cáo viết cho giảng viên: trình bày giải pháp cuối cùng và kết quả. Không đưa chuyện nội bộ của nhóm (review, nhắc tên `AGENT.md`, lỗi trong các bản nháp) vào.
- Mỗi khẳng định nên có số liệu hoặc nguồn. Số liệu phải đo trên code cuối, và ghi rõ môi trường đo.
- Không dán mã nguồn dài; chỉ cần nêu tên hàm, tên tệp.

## Làm việc với agent

Agent không phải lúc nào cũng tự đọc [AGENT.md](AGENT.md). Hãy mở đầu mỗi phiên bằng câu sau:

> Đọc AGENT.md trước. Mình là `<tên>`, đang làm phần `<phần việc>` trên nhánh `<nhánh>`.

Dù agent viết phần nào, bạn vẫn là người chịu trách nhiệm về phần đó. Hãy đọc và chạy thử code, và bảo đảm tự giải thích được.

## Danh sách kiểm tra trước khi nộp

- [ ] Từ một bản clone mới của `main` trên Linux, `make` biên dịch được và không có cảnh báo.
- [ ] Chạy không tham số sinh được `p` 512 bit, và hai bí mật chung trùng nhau.
- [ ] Kiểm thử đối chiếu đạt, không có ca sai.
- [ ] Báo cáo có đủ 6 mục của đề, gồm cả mục 3 (điểm cộng), có lệnh build và cách chạy, và có tên cùng MSSV của cả 3 người.
- [ ] Báo cáo không còn chỗ trống `[...]`: tìm dấu `[` trong `main.tex` và `sections/`. Bảng phân công đã điền mức độ hoàn thành.
- [ ] Biên dịch báo cáo hai lần (`pdflatex main.tex`) để mục lục đúng, rồi chép `main.pdf` vào `project_01_report/`.
- [ ] File nộp đúng tên và đúng cấu trúc. `project_01_source/` chứa mọi file cần để build (`.cpp`, `.h`, `.c`, `Makefile`). Không đưa vào `.gitkeep`, file build, `tests/`, `report_src/`, `docs/`, và cả `template_bao_cao.zip` đang nằm trong `project_01_report/` trên máy Cao:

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

- [x] **Hạn nộp:** 7:00 sáng thứ Ba 17/11/2026.
- [ ] **Trang bìa:** điền loại báo cáo, tên giảng viên và lớp vào `report_src/main.tex` (các dòng đang để `[...]`).
- [ ] **Phiên bản đề:** PDF được tạo ngày 30/10/2025, cần xác nhận đây là đề của năm nay.
- [ ] **Thứ tự MSSV trong tên file:** đề yêu cầu theo danh sách lớp. Tên trên đang xếp theo MSSV tăng dần, cần đối chiếu lại.
- [ ] **Quy định về AI:** đề không nhắc đến việc này. Kiểm tra quy định của môn để biết có cần khai báo trong báo cáo không.
