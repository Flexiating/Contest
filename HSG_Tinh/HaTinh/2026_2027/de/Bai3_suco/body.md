Mạng gồm $n$ trạm và $m$ đường nối hai chiều, hai trạm bất kì đều liên lạc được với nhau và giữa hai trạm có không quá một đường nối. Có $q$ câu hỏi độc lập, mỗi câu hỏi cho bốn số $u, v, w, k$: giả sử trạm $w$ bị hỏng, tức là mất trạm $w$ cùng mọi đường nối của nó.

- Nếu $u = w$ hoặc $v = w$, hoặc $u$ và $v$ không còn liên lạc được với nhau thì kết quả là $0$.
- Nếu còn liên lạc được và $k = 0$ thì kết quả là $1$.
- Nếu còn liên lạc được và $k \ge 1$ thì kết quả là số hiệu nhỏ thứ $k$ trong các trạm còn liên lạc được với $u$ (kể cả $u$), hoặc $0$ nếu có ít hơn $k$ trạm như vậy.

**Yêu cầu:** Trả lời các câu hỏi.
