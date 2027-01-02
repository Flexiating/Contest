Mạng có $N$ trạm nối với nhau bằng $N - 1$ đường truyền, giữa hai trạm bất kì luôn có đường đi. Khoảng cách giữa hai trạm là số đường truyền trên đường đi giữa chúng.

Cho một tập $S$ gồm một số trạm. Một trạm $h$ bất kì (có thể không thuộc $S$) có độ trễ bằng tổng khoảng cách từ $h$ tới mọi trạm của $S$. **Độ linh hoạt** của $S$ là số trạm $h$ có độ trễ nhỏ nhất.

**Yêu cầu:** Với mỗi $j = 1, 2, \ldots, N$, tìm độ linh hoạt lớn nhất của một tập $S$ có đúng $j$ trạm.
