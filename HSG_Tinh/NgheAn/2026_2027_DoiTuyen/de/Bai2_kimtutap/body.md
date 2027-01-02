Một kim tự tháp được xếp từ các khối lập phương đen hoặc trắng. Tầng $0$ là bảng vuông $N \times N$, tầng $h$ là bảng vuông $(N - h) \times (N - h)$. Các hàng và cột ở mỗi tầng được đánh số từ $0$.

Khối ở tầng $h \ge 1$, hàng $x$, cột $y$ nằm trên bốn khối của tầng $h - 1$: $(x, y)$, $(x, y + 1)$, $(x + 1, y)$, $(x + 1, y + 1)$. Khối đó màu đen nếu bốn khối này xếp như bàn cờ, tức là hai khối chéo nhau thì cùng màu và hai khối kề nhau thì khác màu. Ngược lại khối đó màu trắng.

**Yêu cầu:** Cho màu của tầng $0$, trả lời $Q$ câu hỏi về màu của khối ở tầng $h$, hàng $x$, cột $y$.
