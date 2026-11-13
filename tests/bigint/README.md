# Tái lập số liệu phần BigInt

Chạy từ thư mục gốc repo trên Linux/WSL. Các tệp ở đây bổ sung cho bộ kiểm thử
chung trong `tests/`: kiểm tra trực tiếp giao diện `BigInt` và đo hiệu năng.

```sh
mkdir -p project_01_source/build
g++ -std=c++14 -O2 -Wall -Wextra -Wpedantic -I project_01_source tests/bigint/check.cpp project_01_source/bigint.cpp -o project_01_source/build/bigint-check
./project_01_source/build/bigint-check
g++ -std=c++14 -O2 -Wall -Wextra -Wpedantic -I project_01_source tests/bigint/benchmark.cpp project_01_source/bigint.cpp -o project_01_source/build/bigint-bench
./project_01_source/build/bigint-bench
cd tests && make
```

Lần đo ngày 11/11/2026: Kali GNU/Linux 2026.2 trên WSL2, kernel
6.6.87.2-microsoft-standard-WSL2, Intel Core i5-12450HX, 12 CPU logic,
g++ (Debian 16.2.0-1) 16.2.0, cờ biên dịch như trên.

- Kiểm tra trực tiếp giao diện: **170/170**.
- Nhóm `So lon (Long)` của `tests/diff_test.py`: **257865/257865**.
- `make` tổng trả mã 1 vì các hàm random, prime, dh vẫn là khung rỗng;
  không coi đây là kết quả đạt toàn bộ chương trình.
- Báo cáo: chạy `pdflatex -interaction=nonstopmode -halt-on-error main.tex`
  hai lần từ `report_src/` (cần pdfLaTeX và vntex).

```csv
bits,mul_ns,div_ns,mod_ns,pow_ms
512,172.45,480.35,464.72,0.49
1024,580.59,1274.69,1254.24,2.86
2048,2260.00,4173.36,4160.27,20.36
```

Benchmark dùng 128 bộ toán hạng xác định cho mỗi kích thước; đặt bit cao
nhất để đủ n bit. Nhân dùng n × n bit; chia/lấy dư dùng 2n / n bit;
lũy thừa dùng cơ số, số mũ và mô-đun đều n bit. Làm nóng 128 lần mỗi phép;
đo 20000 lần nhân/chia/lấy dư, 100 lần lũy thừa. Dùng steady_clock,
tiêu thụ kết quả qua biến volatile để tránh bỏ phép tính. Số liệu là
trung bình một lượt đo, chưa định lượng biến thiên giữa các lượt.
Dữ liệu tổng hợp chỉ dùng đo hiệu năng, không dùng sinh khóa.
