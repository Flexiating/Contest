Các sản phẩm được đánh số từ $0$ tới $N$. Màu của mỗi sản phẩm là số dư khi chia số hiệu của nó cho $K$. Người ta xếp các sản phẩm thành hàng theo nhóm màu, trong mỗi nhóm số hiệu giảm dần:

- nếu $X = 0$, thứ tự các màu là $0, 1, \ldots, K - 1$;
- nếu $X > 0$, thứ tự các màu là $X, X + 1, \ldots, K - 1$, rồi màu $0$, rồi $1, 2, \ldots, X - 1$.

**Yêu cầu:** Trả lời $Q$ câu hỏi, mỗi câu hỏi cho $N, K, X, D$: sản phẩm đứng thứ $D$ trong hàng có số hiệu bao nhiêu?
