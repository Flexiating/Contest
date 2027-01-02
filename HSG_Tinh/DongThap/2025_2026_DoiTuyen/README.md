# Chọn đội tuyển Đồng Tháp dự HSG quốc gia, năm học 2025-2026

Thi ngày 16/09/2025, thời gian 180 phút.

| Bài | Tên | Mã | Điểm trong đề |
|---|---|---|---|
| 1 | Hệ thống | `STSYS` | 7 |
| 2 | Chuỗi DNA | `DNASEQ` | 7 |
| 3 | Hội thảo tối ưu hóa | `ORCONF` | 6 |

Đề trong `de/` được viết lại để luyện tập, không phải nguyên văn đề của Sở. Nội dung đối chiếu theo [trang này](https://bumbii.tech/hoc-sinh-gioi/thpt/2025-2026/dong-thap-chon-doi-tuyen-qg/).

Đây là đề của ngày thi thứ nhất. Đề gốc không ghi giới hạn thời gian và bộ nhớ. Vài chỗ khác đề gốc:

- STSYS: $q \le 150\,000$ thay cho $200\,000$ để mỗi test không quá 4 MB, cách giải vẫn như cũ.
- DNASEQ: nguồn ghi ví dụ thứ nhất là `2 1 / 0` với kết quả `2`, không khớp với đề (chỉ có xâu `11` không chứa `0`), nên ví dụ này được bỏ.
- ORCONF: thêm điều kiện kết quả có giá trị tuyệt đối không quá $9 \cdot 10^{18}$, vì với giới hạn gốc kết quả có thể vượt quá số nguyên 64 bit.

Mỗi bài có lời giải chính (tên viết hoa) và `trau.cpp` để đối chiếu; `sai_*.cpp` là lỗi hay gặp. Test không để trong repo.
