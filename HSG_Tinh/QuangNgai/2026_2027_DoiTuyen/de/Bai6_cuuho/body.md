Có $n$ thành phố và $m$ con đường hai chiều, hai thành phố bất kì đều đi được tới nhau. Trung tâm cứu hộ đặt ở thành phố $S$. Người ta dựng một cây có gốc $S$ như sau: với mỗi thành phố $v \ne S$, cha của $v$ là thành phố $u$ có số hiệu nhỏ nhất trong các thành phố kề $v$ mà có một đường đi ngắn nhất từ $S$ tới $v$ với chặng cuối đi từ $u$ sang $v$.

Ban đầu các thành phố đều chưa có hàng cứu trợ. Có $q$ sự kiện thuộc hai loại:

- `1 u x`: chuyển thêm $x$ đơn vị hàng tới thành phố $u$;
- `2 u v`: tính tổng số hàng đang có ở các thành phố trên đường đi từ $u$ tới $v$ trong cây, kể cả $u$ và $v$.

**Yêu cầu:** Trả lời các sự kiện loại $2$.
