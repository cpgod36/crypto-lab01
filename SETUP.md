# Hướng dẫn cho thành viên nhóm

Tài liệu này giúp bạn cài đặt và làm việc trên repo Lab 01 (số nguyên tố an toàn và trao đổi khóa Diffie-Hellman). Đề bài nằm ở [Lab01.md](Lab01.md), bản gốc là [Lab01.pdf](Lab01.pdf).

## Ai làm gì

| Thành viên | MSSV | Nhánh | Phần code | Phần báo cáo |
|---|---|---|---|---|
| Võ Phùng Nhật Long | 24120088 | `bigint` | `BigInt`, `modular_exponentiation` | Mục 1. Hệ thống số lớn |
| Trần Nam Việt | 24120155 | `prime-rng` | Miller-Rabin, `generate_safe_prime`, bộ sinh ngẫu nhiên | Mục 2. Kiểm tra nguyên tố, mục 3. Số ngẫu nhiên (điểm cộng) |
| Phan Chí Cao (lead) | 24120026 | `dh-main` | `generate_private_key`, chọn `g`, `main`, ghép và kiểm thử | Mục 4, 5, 6; ghép báo cáo; đóng gói zip |

## Cài đặt

1. Cài các công cụ sau:
   - **Git**.
   - **g++ hỗ trợ C++14**. Trên Windows có thể dùng MSYS2 (gói `mingw-w64-ucrt-x86_64-gcc`).
   - **Python 3** để chạy kiểm thử đối chiếu, kèm thư viện: `pip install sympy cryptography`.
   - **GitHub CLI (`gh`)** nếu muốn tạo pull request từ terminal. Công cụ này không bắt buộc.
2. Gửi username GitHub cho Cao để được mời vào repo, rồi chấp nhận lời mời.
3. Tải repo về và khai báo tên của bạn:

   ```bash
   git clone https://github.com/cpgod36/crypto-lab01.git
   cd crypto-lab01
   git config user.name "Tên của bạn"
   git config user.email "email-github-của-bạn"
   ```

4. Tạo nhánh của bạn, thay `<nhánh>` bằng tên trong bảng trên:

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

2. **Chỉ sửa phần của bạn.** Cần đổi phần của người khác thì nhắn người đó trước.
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

Toàn bộ mã nguồn nằm trong `project_01_source/`. `main.cpp` include các file còn lại, nên chỉ cần biên dịch một file:

```bash
cd project_01_source
g++ -std=c++14 -O2 -Wall -Wextra -pedantic main.cpp -o dh
./dh
```

Lệnh `g++ -std=c++14 *.cpp` cũng phải biên dịch được, vì mình chưa biết người chấm sẽ dùng lệnh nào. Quy tắc viết code để đạt điều này nằm trong [AGENT.md](AGENT.md).

Kiểm thử đối chiếu nằm trong `tests/`. Nó so kết quả của chương trình với Python, `sympy` và `cryptography`. Chạy từ thư mục gốc của repo, sau khi đã biên dịch `dh`:

```bash
g++ -std=c++14 -O2 -Wno-unused-function tests/harness.cpp -o harness
python tests/diff_test.py ./harness ./project_01_source/dh
```

Hiện chưa chạy được vì chưa có `main.cpp`. Bộ kiểm thử cũng cần code đúng các tên hàm ghi trong [AGENT.md](AGENT.md). Nếu nhóm đổi tên thì sửa `tests/` cho khớp.

## Thứ tự làm

1. **Long và Việt chốt giao diện `BigInt`** dựa trên đề xuất trong [AGENT.md](AGENT.md). Long merge sớm một bản khung để hai bạn còn lại có thể biên dịch.
2. **Mỗi người làm phần của mình.** Khi `BigInt` chưa xong, có thể tạm thử logic bằng số nhỏ.
3. **Cao ghép và chạy toàn bộ kiểm thử.**
4. **Mỗi người viết phần báo cáo của mình** thành một file `.md` trong `report_src/`, gồm cả số liệu đo được. Cao ghép lại thành PDF.
5. **Cao đóng gói và nộp** theo danh sách kiểm tra dưới đây.

## Làm việc với agent

Agent không phải lúc nào cũng tự đọc [AGENT.md](AGENT.md). Hãy mở đầu mỗi phiên bằng câu sau:

> Đọc AGENT.md trước. Mình là `<tên>`, đang làm phần `<phần việc>` trên nhánh `<nhánh>`.

Dù agent viết phần nào, bạn vẫn là người chịu trách nhiệm về phần đó. Hãy đọc và chạy thử code, và bảo đảm tự giải thích được.

## Danh sách kiểm tra trước khi nộp

- [ ] `g++ -std=c++14 main.cpp` và `g++ -std=c++14 *.cpp` đều biên dịch được từ bản sao mới của `main`.
- [ ] Chạy không tham số sinh được `p` 512 bit, và hai bí mật chung trùng nhau.
- [ ] Kiểm thử đối chiếu đạt, không có ca sai.
- [ ] Báo cáo có đủ 6 mục của đề, gồm cả mục 3 (điểm cộng), và có tên cùng MSSV của cả 3 người.
- [ ] File nộp đúng tên và đúng cấu trúc, không có file nào khác (kể cả `.gitkeep`, `.exe`, `tests/`, `report_src/`):

  ```text
  24120026-24120088-24120155.zip
  ├── project_01_source
  │   └── *.cpp
  └── project_01_report
      └── *.pdf
  ```

## Việc cần xác nhận

Cao phụ trách các việc này và cập nhật lại đây khi có kết quả:

- [ ] **Hạn nộp:** đề chỉ ghi 2 tuần kể từ lúc đăng. Xem ngày cụ thể trên trang môn học.
- [ ] **Phiên bản đề:** PDF được tạo ngày 30/10/2025, cần xác nhận đây là đề của năm nay.
- [ ] **Thứ tự MSSV trong tên file:** đề yêu cầu theo danh sách lớp. Tên trên đang xếp theo MSSV tăng dần, cần đối chiếu lại.
- [ ] **Hỏi giảng viên** (gửi cả nvqhuy@fit.hcmus.edu.vn và ndhy@fit.hcmus.edu.vn):
  - Có được dùng thư viện số lớn không? Trong lúc chờ, nhóm tự viết toàn bộ.
  - Có được nộp nhiều file `.cpp` hoặc file `.h` không? Trong lúc chờ, nhóm chỉ dùng `.cpp`.
- [ ] **Quy định về AI:** đề không nhắc đến việc này. Kiểm tra quy định của môn để biết có cần khai báo trong báo cáo không.
