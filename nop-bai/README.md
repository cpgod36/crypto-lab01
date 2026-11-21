# Bài đã nộp lên Moodle

`24120026-24120088-24120155.zip` là bản nộp cuối cùng (đóng gói ngày 16/11/2026 lúc 19:44 bằng `tools/package.sh`).

| Thông tin | Giá trị |
|---|---|
| SHA-256 của file zip | `def2384608ba6c786a4c36187e39c42172b7d32ffc7d78cdc3cc10b282e3ab07` |
| Kích thước | 514.763 byte |
| Nội dung | `project_01_source/` (mã nguồn, `Makefile`, `README.txt`, `lib/fips202/`) và `project_01_report/24120026-24120088-24120155.pdf` (25 trang) |
| Mã nguồn | Giống hệt tag `code-freeze`, cộng thêm `README.txt` |

## Kiểm tra bản tải từ Moodle có đúng bản này không

Trước buổi vấn đáp, mỗi người tải bài nộp **trực tiếp từ Moodle** (đây là yêu cầu của giảng viên), rồi so mã SHA-256 trong WSL:

```bash
sha256sum 24120026-24120088-24120155.zip
```

Kết quả phải đúng bằng mã ở bảng trên. Nếu khác, báo Cao ngay: bản trên Moodle không phải bản này.

## Chạy bản tải từ Moodle

```bash
unzip 24120026-24120088-24120155.zip -d bai-nop
cd bai-nop/project_01_source
make
./dh
```

Dòng cuối phải là `Quá trình tính toán đúng không? Đúng`.
