# Mẫu báo cáo LaTeX

Mẫu báo cáo tiếng Việt dùng chung cho mọi môn của Khoa CNTT, Trường ĐH Khoa học Tự nhiên, ĐHQG-HCM: báo cáo cá nhân hoặc nhóm, đồ án hoặc bài thực hành. Biên dịch bằng pdfLaTeX và `vntex`.

## Cài đặt

Cần một bản LaTeX: [MiKTeX](https://miktex.org/) (Windows) hoặc TeX Live (Linux, macOS). MiKTeX tự tải các gói còn thiếu ở lần biên dịch đầu.

## Biên dịch

Chạy **hai lần** để mục lục và tham chiếu chéo được cập nhật:

```bash
pdflatex main.tex
pdflatex main.tex
```

Trong VS Code, cài extension LaTeX Workshop. Mẫu đã có sẵn `.vscode/settings.json`: mỗi lần lưu tệp `.tex` sẽ tự biên dịch hai lần, và PDF mở trong một tab của VS Code.

## Bắt đầu một báo cáo mới

1. Sửa khối **THÔNG TIN BÁO CÁO** ở đầu `main.tex`: loại báo cáo, môn học, đề tài, giảng viên, lớp, danh sách thành viên, thời gian. Dòng nào để trống `{}` thì trang bìa tự ẩn dòng đó, ví dụ không có giảng viên thực hành hay không đặt tên nhóm.
2. Chọn các phần cần dùng trong mục **3. Nội dung chính** của `main.tex`:
   - Báo cáo cá nhân: xóa dòng `\input{sections/phan_cong}`.
   - Cần link video, tóm tắt: bỏ `%` trước `\input{sections/thong_tin}`.
   - Cần phụ lục (số liệu đầy đủ, khai báo sử dụng AI nếu môn yêu cầu): bỏ `%` trước ba dòng Phụ lục.
3. Viết nội dung trong `sections/`. Tệp `noi_dung.tex` có ví dụ cho mọi thành phần: sao chép phần cần dùng rồi xóa phần còn lại. Nên tách nội dung thành nhiều tệp (ví dụ `giai_phap.tex`, `kiem_thu.tex`) rồi khai báo bằng `\input{sections/ten_tep}` trong `main.tex`.
4. Thay `images/hinh_mau.png`, `images/sodo1.pdf` bằng hình của bạn. Giữ `images/logo.png`.
5. Trước khi nộp, tìm dấu `[` trong `main.tex` và `sections/` để chắc chắn không còn chỗ trống chưa điền, và xóa các tệp ví dụ không dùng.

## Cấu trúc

```
main.tex            Cấu hình chung, thông tin báo cáo, thứ tự các phần
sections/
  title.tex         Trang bìa (không cần sửa)
  thong_tin.tex     Tùy chọn: link video, mã nguồn, tóm tắt
  phan_cong.tex     Báo cáo nhóm: phân công, mức độ hoàn thành
  noi_dung.tex      Ví dụ các thành phần trình bày
  ket_luan.tex      Kết luận
  phu_luc.tex       Tùy chọn: phụ lục
  tailieu.tex       Tài liệu tham khảo
images/             Logo, hình, sơ đồ đã xuất PDF
diagrams/           Nguồn sơ đồ Mermaid và script xuất PDF
```

## Gợi ý về nội dung

- Báo cáo viết cho giảng viên đọc: trình bày giải pháp cuối cùng, kết quả, quy ước và khó khăn kỹ thuật. Không đưa vào chuyện nội bộ của nhóm như quá trình chia việc, review, nhắc nhở, hay lỗi trong các bản nháp.
- Văn phong học thuật, ngắn gọn; mỗi khẳng định nên có số liệu hoặc hình minh chứng.
- Bám theo cấu trúc mà đề bài yêu cầu, không theo khuôn của báo cáo môn khác.
- Không dán mã nguồn dài vào báo cáo nếu đề không yêu cầu; nêu tên hàm, tên tệp là đủ.

## Vẽ sơ đồ (không bắt buộc)

- **TikZ:** vẽ trực tiếp trong `.tex`, xem ví dụ trong `noi_dung.tex`. Không cần công cụ ngoài.
- **Mermaid:** viết vào `diagrams/sodoN.mmd`, rồi chạy `python diagrams/render.py` để tạo `images/sodoN.pdf`. Script cần Google Chrome và tệp `mermaid.min.js` của extension VS Code **Markdown PDF Plus**; đường dẫn của hai thứ này nằm ở đầu `render.py`, sửa lại nếu máy khác hoặc extension đổi phiên bản.

## Lỗi thường gặp

| Hiện tượng | Cách xử lý |
|---|---|
| `Unicode character ... not set up` | Khai báo ký tự đó bằng `\newunicodechar` trong `main.tex` |
| Dấu `_`, `%`, `&`, `#` gây lỗi | Viết `\_`, `\%`, `\&`, `\#` |
| `<<` trong `\texttt` hiện thành « | Viết `<{}<`; tương tự `>{}>` |
| Dòng bắt đầu bằng `[` ngay sau `\item` hoặc `\\` bị lỗi hoặc mất chữ | LaTeX hiểu `[` là tham số; viết `{[}` thay cho `[` |
| Tên hàm dài tràn lề | Chèn `\allowbreak{}` sau dấu `\_`; mẫu đã bật `\emergencystretch` để giảm tràn lề |
| Mục lục sai hoặc trống | Biên dịch thêm một lần |
| Cần chú thích và số thứ tự cho bảng | Thêm `\caption{...}\label{...} \\` làm dòng đầu của `longtable`. Bảng không có chú thích thì đặt `\addtocounter{table}{-1}` ngay sau bảng, nếu không số bảng sẽ nhảy |
| Đường kẻ bảng thừa ở đầu trang | Trong `longtable`, đặt `\hline` cuối cùng ở `\endlastfoot`, dòng cuối bảng không có `\hline` |
| Hình chụp màn hình có chữ quá nhỏ | Chụp cửa sổ ở kích thước vừa phải thay vì toàn màn hình, hoặc cắt bỏ vùng trống trước khi chèn |
| Khoảng trắng lớn cuối trang | Hình dùng `[H]` không vừa phần còn lại của trang; đổi sang `[!htbp]` để hình tự dịch |
