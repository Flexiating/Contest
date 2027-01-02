Có $n$ địa điểm nối với nhau bằng $n - 1$ con đường, hai địa điểm bất kì có đúng một đường đi đơn. Địa điểm $i$ có độ hấp dẫn $A_i$. Khi đi từ $u$ tới $v$, du khách dừng chân ở một địa điểm nếu độ hấp dẫn của nó không nhỏ hơn độ hấp dẫn của mọi địa điểm đã đi qua trước đó. Như vậy du khách luôn dừng ở $u$.

Có $Q$ sự kiện thuộc hai loại:

- `1 u x`: độ hấp dẫn của địa điểm $u$ đổi thành $x$;
- `2 u v`: đếm số địa điểm dừng chân khi đi từ $u$ tới $v$, kể cả hai đầu.

**Yêu cầu:** Trả lời các sự kiện loại $2$.
