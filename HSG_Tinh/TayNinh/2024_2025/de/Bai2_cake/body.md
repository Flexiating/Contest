Có $N$ chiếc bánh xếp thành hàng, chiếc thứ $i$ có độ ngon $A_i$. Cần chọn $K$ chiếc ở các vị trí $p_1 < p_2 < \cdots < p_K$ sao cho hai vị trí liên tiếp cách nhau không quá $M$:
$$1 \le p_i - p_{i-1} \le M \quad (2 \le i \le K).$$
Chiếc đầu tiên chọn ở đâu cũng được. Điểm của cách chọn là $1 \cdot A_{p_1} + 2 \cdot A_{p_2} + \cdots + K \cdot A_{p_K}$.

**Yêu cầu:** Tìm điểm lớn nhất.
