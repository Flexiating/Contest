# PREVOI LQL ngày 5

Contest trên site: slug `prevoi-lql-ngay-5`. Giờ thi ghi trong `tools/make_sql.py` là giờ tạm.

| Bài | Lời giải chính | Ý tưởng |
|---|---|---|
| 1. Lễ hội Ẩm thực Đường phố | `Bai1_streetfood/STREETFOOD.cpp` | Cố định đầu trái hai đoạn, O(n² · k) với k ≤ 50 |
| 2. Hệ thống điều hướng Drone | `Bai2_drone/DRONE.cpp` | Chuỗi x lệnh dọc, y lệnh ngang an toàn khi có hình chữ nhật toàn 0 cỡ (x+1) × (y+1); đếm C(x+y, x) · 2^(x+y), O(NM) |
| 3. Điều chỉnh cường độ | `Bai3_isasignal/ISASIGNAL.cpp` | Siết b hai chiều; mỗi trạm chỉ phụ thuộc hai trạm đã đặt gần nhất, O(n) |

- `trau*`: lời giải khác để đối chiếu. `sai_*`: lời giải sai để thử độ mạnh của test.
- `tests/subK/NN.inp|out`: 50 test mỗi bài. Sinh lại: `python3 gen_tests.py tests` trong thư mục của bài, rồi chạy lời giải chính để có `.out`.
- `de/PREVOI_LQL_Ngay5.pdf`: đề. Đề gốc dùng file `.INP/.OUT`; trên site bài làm đọc stdin, in stdout.
- Bài 3: site giới hạn 4 MB mỗi file và 64 MB mỗi bài, nên test n = 3·10⁵ dùng số nhỏ, test số lớn (b tới 10¹⁵) dùng n tới 10⁵.
- Máy chấm của site cấp tối đa 500 MB cho mỗi lần chạy, dù đề ghi 1 GB.
- Đề do quản trị viên của đội cung cấp. Test và lời giải do AI (Claude) soạn.
