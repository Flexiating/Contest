Có $N$ quân domino xếp thành hàng. Nếu chưa bị đổ từ trước, quân thứ $i$ sẽ tự đổ vào giây $t_i$. Quân $i$ đổ vào giây $s$ thì quân $i + 1$ sẽ đổ vào giây $s + 1$, nếu nó chưa đổ.

Cần đặt đúng $D$ bức tường vào các khoảng trống giữa hai quân liền nhau, mỗi khoảng trống có không quá một bức tường. Nếu giữa quân $i$ và quân $i + 1$ có tường thì quân $i$ đổ không làm đổ quân $i + 1$.

**Yêu cầu:** Chọn chỗ đặt tường để số quân đã đổ tính tới hết giây $T$ là ít nhất.
