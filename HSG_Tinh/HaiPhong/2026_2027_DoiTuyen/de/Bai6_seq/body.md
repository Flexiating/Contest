Cho $n$ phần tử, phần tử thứ $i$ có giá trị $a_i$ và hai số $x_i, y_i$. Hai phần tử $i < j$ ghép được với nhau nếu khoảng cách $j - i$ thoả mãn cả hai điều kiện:

- $x_i \le j - i \le y_i$;
- $x_j \le j - i \le y_j$.

**Yêu cầu:** Với mỗi truy vấn $(l, r)$, xét các cặp ghép được với $l \le i < j \le r$ và tìm giá trị lớn nhất của $|a_i - a_j|$.
