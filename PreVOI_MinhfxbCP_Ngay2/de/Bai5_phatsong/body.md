Một đài truyền hình có $N$ trạm, đánh số từ $1$ đến $N$, được nối với nhau bằng $N - 1$ đường truyền hai chiều sao cho giữa hai trạm bất kỳ có đúng một đường đi đơn qua các đường truyền.

Để tiết kiệm điện, mỗi đường truyền chỉ hoạt động trong một khoảng thời gian mỗi ngày: đường truyền thứ $i$ nối hai trạm $u_i, v_i$ và hoạt động liên tục từ thời điểm $l_i$ đến thời điểm $r_i$.

Một buổi phát sóng trực tiếp giữa hai trạm $u$ và $v$ kéo dài đúng $K$ đơn vị thời gian liên tục. Trong **suốt** buổi phát, mọi đường truyền trên đường đi đơn từ $u$ đến $v$ đều phải hoạt động. Nói cách khác, cặp trạm $(u, v)$ phát sóng được nếu tồn tại thời điểm $t$ sao cho mọi đường truyền $i$ trên đường đi từ $u$ đến $v$ đều thoả mãn $l_i \le t$ và $t + K \le r_i$.

**Yêu cầu:** Hãy đếm số cặp trạm $(u, v)$ với $1 \le u < v \le N$ phát sóng được.
