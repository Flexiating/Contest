### Subtask

Gọi $N$, $M$ lần lượt là tổng $n$, tổng $m$ của mọi bộ dữ liệu trong một test.

| Subtask | Điểm | Ràng buộc thêm |
|---|---|---|
| 1 | 15% (1,05 điểm) | $N, M \le 2000$; mỗi bộ dữ liệu có $n + m \le 14$ |
| 2 | 25% (1,75 điểm) | $N, M \le 2000$ |
| 3 | 25% (1,75 điểm) | Mỗi bộ dữ liệu là một cây ($m = n - 1$, liên thông) hoặc một chu trình đơn ($m = n \ge 3$, hành lang thứ $i$ nối toà nhà $i$ và $i \bmod n + 1$) |
| 4 | 15% (1,05 điểm) | Mỗi bộ dữ liệu thoả mãn một trong hai điều kiện: mọi $c_i = 1$; hoặc mọi $i$ có $d_{a_i} = c_i$ và $a_i < b_i$ |
| 5 | 20% (1,4 điểm) | Không có ràng buộc gì thêm |

Một subtask chỉ được tính điểm khi chương trình cho kết quả đúng ở tất cả các test của subtask đó.

Dữ liệu vào đọc từ thiết bị vào chuẩn, kết quả ghi ra thiết bị ra chuẩn.
