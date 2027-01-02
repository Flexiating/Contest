Xe Atlas đi thẳng lần lượt qua $n$ trạm $T_1, T_2, \ldots, T_n$ với vận tốc không đổi. Robot Nova xuất phát cùng lúc ở $T_1$, nhanh gấp đôi Atlas, và phải có mặt ở mỗi trạm không muộn hơn Atlas.

Có $m$ mẫu vật, mẫu thứ $j$ ở điểm $P_j$. Trên đường từ trạm $T_i$ tới trạm $T_{i+1}$, Nova ghé được nhiều nhất một mẫu, và chỉ ghé được $P_j$ khi
$$d(T_i, P_j) + d(P_j, T_{i+1}) \le 2 \cdot d(T_i, T_{i+1}),$$
trong đó $d$ là khoảng cách giữa hai điểm. Mỗi mẫu chỉ thu được một lần.

**Yêu cầu:** Tìm số mẫu vật nhiều nhất Nova thu được.
