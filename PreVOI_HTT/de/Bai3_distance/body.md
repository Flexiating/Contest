Trên mặt phẳng Descartes, khoảng cách Manhattan giữa hai điểm $(x_1, y_1)$ và $(x_2, y_2)$ là $|x_1 - x_2| + |y_1 - y_2|$.

Cho $N$ điểm được đánh số từ $0$ đến $N - 1$, toạ độ điểm thứ $i$ là $(x_i, y_i)$, và $T$ thao tác thuộc một trong hai loại:

- Cập nhật dạng `U i x y`: thay đổi toạ độ của điểm thứ $i$ thành $(x, y)$.
- Truy vấn dạng `Q L R`: tìm khoảng cách Manhattan lớn nhất giữa hai điểm có chỉ số nằm trong đoạn từ $L$ đến $R$; nếu $L = R$ thì khoảng cách đó bằng $0$.

Với mỗi truy vấn `Q L R`, hãy tìm khoảng cách Manhattan lớn nhất tương ứng.
