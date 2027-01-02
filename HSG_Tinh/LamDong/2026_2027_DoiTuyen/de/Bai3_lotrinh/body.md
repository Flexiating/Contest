Đất nước có $n$ thành phố nối với nhau bằng $n - 1$ con đường hai chiều, từ thành phố nào cũng đi được tới mọi thành phố khác. Đi hết một con đường mất một ngày. Gọi $d(x, y)$ là số ngày đi từ $x$ tới $y$. Mỗi thành phố $i$ có cấp độ $a_i$ từ $1$ tới $m$; thành phố $1$ có cấp $1$, thành phố $n$ có cấp $m$.

Một lộ trình là dãy thành phố $u_1, u_2, \ldots, u_m$ với $u_1 = 1$, $u_m = n$ và thành phố $u_k$ có cấp $k$ với mọi $k$ từ $2$ tới $m - 1$. Thời gian của lộ trình là $d(u_1, u_2) + d(u_2, u_3) + \ldots + d(u_{m-1}, u_m)$. Các thành phố đi ngang qua không tính là điểm dừng.

**Yêu cầu:** Tính tổng thời gian của mọi lộ trình theo mô đun $10^9 + 7$.
