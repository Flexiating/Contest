Một hội khoa học dự định tổ chức $n$ sự kiện, đánh số từ $1$ đến $n$. Sự kiện thứ $i$ bắt đầu ở thời điểm $l_i$ và kết thúc ở thời điểm $r_i$. Các sự kiện có thể chồng lên nhau, thậm chí trùng nhau hoàn toàn.

Hai sự kiện $i$ và $j$ **không giao nhau** nếu $r_i < l_j$ hoặc $r_j < l_i$. Nói riêng, hai sự kiện có chung một đầu mút (ví dụ $[1, 2]$ và $[2, 3]$) được coi là giao nhau.

Một tập sự kiện là **tương thích** nếu hai sự kiện khác nhau bất kì trong tập đều không giao nhau. Gọi $m$ là số sự kiện của tập tương thích lớn nhất; tỉ số $n / m$ được gọi là **độ dày** của kế hoạch.

Vì ngân sách bị cắt giảm, ban tổ chức muốn giảm một nửa số sự kiện nhưng giữ nguyên độ dày, tức là số sự kiện của tập tương thích lớn nhất cũng phải giảm đúng một nửa. Ban đầu cả $n$ và $m$ đều chẵn.

Hãy chọn ra $n / 2$ sự kiện sao cho tập tương thích lớn nhất trong các sự kiện được chọn có đúng $m / 2$ sự kiện.
