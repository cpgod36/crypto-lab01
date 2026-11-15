SỐ NGUYÊN TỐ & TRAO ĐỔI KHÓA DIFFIE-HELLMAN
Nhóm: 24120026 - 24120088 - 24120155

YÊU CẦU
  - Linux có glibc >= 2.25 (thư viện sinh số ngẫu nhiên dùng getrandom trong <sys/random.h>).
    Không biên dịch được bằng MSVC hoặc MinGW trên Windows; có thể dùng WSL.
  - Trình biên dịch hỗ trợ C++14 (g++ hoặc clang++).

BIÊN DỊCH (trong thư mục này, chọn một trong hai cách)
  make                              -> tạo tệp chạy ./dh  ("make clean" để dọn)
  g++ -std=c++14 -O2 *.cpp -o dh    -> không cần make

  Lưu ý: không thêm các tệp trong lib/fips202/ vào lệnh biên dịch. Tệp prng_lib.cpp đã gộp
  các tệp này; biên dịch thêm chúng sẽ gây lỗi định nghĩa trùng khi liên kết.

CHẠY
  ./dh                   p 512 bit, 40 vòng Miller-Rabin, seed lấy từ hệ điều hành
  ./dh --bits 1024       đổi số bit của p (512 đến 4096)
  ./dh --help            xem mọi tùy chọn

  Mã thoát: 0 khi hai bí mật chung trùng khớp; 1 khi có lỗi hoặc không trùng khớp;
  2 khi tham số dòng lệnh không hợp lệ.

CẤU TRÚC
  bigint.h/.cpp   số nguyên lớn và lũy thừa mô-đun
  random.h/.cpp   sinh số ngẫu nhiên trên thư viện SHAKE128
  prime.h/.cpp    kiểm tra nguyên tố, sinh số nguyên tố an toàn
  dh.h/.cpp       phần tử sinh, khóa riêng, kiểm tra giá trị công khai
  main.cpp        chương trình chính (Alice và Bob trao đổi khóa)
  prng_lib.cpp    gộp thư viện sinh số ngẫu nhiên được cung cấp
  lib/fips202/    thư viện SHAKE128 được cung cấp kèm đề bài (giữ nguyên)
