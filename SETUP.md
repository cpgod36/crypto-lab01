# Hướng dẫn cho thành viên nhóm

Tài liệu này giúp bạn cài đặt và làm việc trên repo Lab 01 (số nguyên tố an toàn và trao đổi khóa Diffie-Hellman). Đề bài nằm ở [Lab01.md](Lab01.md), bản gốc là [Lab01.pdf](Lab01.pdf). Tài liệu giảng viên cấp thêm nằm trong [docs/](docs/).

## Ai làm gì

| Thành viên | MSSV | GitHub | Issue | Nhánh | Phần code | Phần báo cáo |
|---|---|---|---|---|---|---|
| Võ Phùng Nhật Long | 24120088 | `nhlcngdz` | #4 | `bigint-v2` | `bigint.cpp`: số lớn, `modular_exponentiation` | Mục 1. Hệ thống số lớn |
| Trần Nam Việt | 24120155 | `VitVungVe` | #5 | `prime-rng` | `random.cpp`, `prime.cpp`: bọc PRNG của giảng viên, Miller-Rabin, `generate_safe_prime` | Mục 2. Kiểm tra nguyên tố, mục 3. Số ngẫu nhiên (điểm cộng) |
| Phan Chí Cao (lead) | 24120026 | `cpgod36` | #6 | `dh-main` | `dh.cpp`: phần tử sinh, khóa riêng, kiểm tra giá trị công khai; `main.cpp`, `Makefile`, `tests/`; ghép và kiểm thử | Mục 4, 5, 6; ghép báo cáo; đóng gói zip |

**Theo dõi công việc trên GitHub:**
- **Issue tổng #7** (đã ghim) có hạn nộp và các mốc chung.
- **Mỗi người có một issue riêng** với checklist theo ngày. Tick vào khi xong việc.
- **Milestone "Nộp Lab 01"** cho biết phần trăm hoàn thành của cả nhóm.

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
3. **Kiểm tra quyền truy cập repo.** Cả 3 thành viên đã có quyền ghi. Nếu chưa vào được repo, kiểm tra email hoặc https://github.com/notifications để chấp nhận lời mời.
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

5. **Tạo pull request vào `main`** khi xong một phần chạy được. **Chỉ Cao (lead) merge vào `main`**, và Cao được merge mà không cần chờ review, kể cả PR của chính mình. Review của thành viên khác được khuyến khích nhưng không bắt buộc.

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
| `prng_lib.cpp` | Cao | Gom thư viện của giảng viên để `g++ *.cpp` biên dịch được |
| `lib/fips202/` | Giảng viên | Không sửa |

Các tệp `.h` đã khai báo đủ hàm, và đó là giao diện chung của cả nhóm. Các tệp `.cpp` hiện chỉ có hàm rỗng, gọi tới sẽ báo `chua cai dat: <tên hàm>`. **Việc của bạn là thay các hàm rỗng trong tệp của mình bằng phần cài đặt thật, giữ nguyên chữ ký hàm.**

**Biên dịch và chạy** (trên Linux/WSL):

```bash
cd project_01_source
make                # hoặc, không cần make: g++ -std=c++14 -O2 *.cpp -o dh
./dh                # hoặc ./dh --help để xem các tùy chọn
```

Cả hai lệnh biên dịch đều phải chạy được, vì không biết người chấm sẽ dùng lệnh nào. Thêm tệp `.cpp` mới vào `project_01_source/` thì phải thêm cả vào `SRCS` trong `Makefile`. Đừng chép tệp `.cpp` nào từ `lib/` ra ngoài, vì `prng_lib.cpp` đã gom thư viện của giảng viên và chép ra sẽ gây lỗi trùng định nghĩa.

**Kiểm thử** (cần Python 3 và `sympy`):

```bash
cd tests
make
```

Lệnh này build và đối chiếu chương trình với Python và `sympy`, rồi in kết quả theo từng phần: Số lớn (Long), Ngẫu nhiên và Nguyên tố (Việt), Diffie-Hellman và Đầu cuối (Cao). Mỗi người xem phần của mình để biết đã đúng chưa; phần nào dựa trên phần chưa làm xong thì sẽ báo lỗi theo. Bộ kiểm thử đã được thử với một bản cài đặt tham chiếu đúng: đạt tất cả, chạy khoảng 15 giây.

## Lịch làm việc

**Hạn nộp: 7:00 sáng thứ Ba 17/11/2026.** Nhóm tự đặt hạn nộp là **22:00 tối thứ Hai 16/11** để còn thời gian xử lý sự cố.

> **Code đã khóa ngày 13/11 tại tag `code-freeze`**, sớm hơn mốc thứ Bảy trong lịch. Chương trình hoàn chỉnh và đạt toàn bộ kiểm thử. Từ giờ chỉ sửa lỗi nếu phát hiện, không thêm tính năng; số liệu trong báo cáo đo trên bản này. Báo cáo do Cao đảm nhận toàn bộ.

| Ngày | Long | Việt | Cao |
|---|---|---|---|
| **T4 11/11** | Chuyển code `BigInt` từ PR #1 vào `bigint.cpp` mới (nhánh `bigint-v2`), sửa theo review | Cài môi trường; `random.cpp` | ~~Dựng khung mã nguồn, `Makefile`, `tests/`, khung báo cáo~~ (xong, PR #3) |
| **T5 12/11** | Phần "So lon" trong `tests` đạt hết; mở PR, đóng PR #1; đo lại hiệu năng trên Linux | `is_probable_prime`; bắt đầu báo cáo mục 3 (điểm cộng) | `dh.cpp`; đọc lại `main.cpp`; review và merge PR của Long |
| **T6 13/11** | Báo cáo mục 1 | `generate_safe_prime` và sàng; phần "Ngau nhien", "Nguyen to" đạt hết; mở PR | Phần "Diffie-Hellman" đạt hết; báo cáo mục 4 |
| **T7 14/11** | Review PR của Việt | Sửa theo review; viết báo cáo mục 2 | Merge PR của Việt; ghép và kiểm thử đầu cuối trên Linux. **Khóa code cuối ngày** |
| **CN 15/11** | Rà lại mục 1 với số liệu trên code cuối | Hoàn tất mục 2 và 3 | Đo hiệu năng trên code cuối; viết mục 5, 6; điền bảng phân công |
| **T2 16/11** | Đọc chéo bản PDF | Đọc chéo bản PDF | Điền trang bìa, ghép PDF, chạy danh sách kiểm tra, đóng gói zip, **nộp trước 22:00** |

Checklist chi tiết của từng người nằm trong issue #4, #5, #6.

Nguyên tắc chung:

- **Không chờ nhau.** Các tệp `.h` đã cố định giao diện, nên mỗi người viết phần của mình được ngay. Phần nào cần `BigInt` để chạy thử thì tạm dựa trên nhánh `bigint-v2` của Long. Khi PR của Long vào `main` thì merge `main` vào nhánh của mình.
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
- [ ] Commit hết mã nguồn, rồi đóng gói bằng `tools/package.sh` (trên Linux/WSL, từ thư mục gốc repo). Nếu `project_01_report/` có nhiều PDF, chỉ định tệp: `tools/package.sh project_01_report/<tên>.pdf`. Script làm các bước sau:
  - Chỉ lấy các tệp đã commit trong `project_01_source/` và một PDF báo cáo.
  - Biên dịch thử bằng cả `make` và `g++ *.cpp`, chạy `./dh` xem có in "Đúng" không.
  - Tạo `24120026-24120088-24120155.zip` ở thư mục gốc repo, rồi kiểm tra file zip.
- [ ] Mở file zip vừa tạo để xem lại, rồi nộp. File nộp phải đúng tên và đúng cấu trúc. `project_01_source/` chứa mọi file cần để build (`.cpp`, `.h`, `.c`, `Makefile`). Không đưa vào `.gitkeep`, file build, `tests/`, `report_src/`, `docs/`, và cả `template_bao_cao.zip` đang nằm trong `project_01_report/` trên máy Cao:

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
