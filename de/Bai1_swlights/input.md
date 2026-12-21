Mỗi test gồm một hoặc nhiều bộ dữ liệu. Dòng đầu chứa số nguyên $t$ $(1 \le t \le 50\,000)$ là số bộ dữ liệu. Mỗi bộ dữ liệu gồm:

- Dòng đầu chứa hai số nguyên $n, m$ $(1 \le n \le 10^5;\ 0 \le m \le 2 \cdot 10^5)$.
- $m$ dòng tiếp theo, dòng thứ $i$ chứa ba số nguyên $a_i, b_i, c_i$ $(1 \le a_i, b_i \le n;\ a_i \ne b_i;\ 0 \le c_i \le 1)$: có hành lang nối toà nhà $a_i$ với toà nhà $b_i$, trạng thái cần đạt của đèn hành lang là $c_i$ ($0$ là tắt, $1$ là bật).
- Dòng cuối chứa $n$ số nguyên $d_1, d_2, \ldots, d_n$ $(0 \le d_i \le 1)$: trạng thái cần đạt của đèn các toà nhà.

Tổng $n$ của mọi bộ dữ liệu không vượt quá $10^5$, tổng $m$ của mọi bộ dữ liệu không vượt quá $2 \cdot 10^5$.
