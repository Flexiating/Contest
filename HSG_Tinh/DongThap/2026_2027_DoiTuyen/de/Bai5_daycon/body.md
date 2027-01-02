Cho dãy $a_1, \ldots, a_n$. Xét mọi dãy con khác rỗng (bỏ đi một số phần tử, giữ nguyên thứ tự); hai dãy con lấy từ hai tập vị trí khác nhau được tính là hai dãy con, kể cả khi có cùng các giá trị. Xếp tất cả theo thứ tự từ điển tăng dần; nếu dãy này là phần đầu của dãy kia thì dãy ngắn hơn đứng trước.

Mã của dãy con $(s_1, \ldots, s_t)$ là $(s_1 B^{t-1} + s_2 B^{t-2} + \cdots + s_t) \bmod M$.

**Yêu cầu:** In mã của $k$ dãy con đầu tiên.
