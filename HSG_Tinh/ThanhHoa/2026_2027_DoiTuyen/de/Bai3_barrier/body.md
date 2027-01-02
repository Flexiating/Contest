Một con đê gồm $n$ đoạn, đoạn thứ $i$ lúc đầu cao $a_i$. Một đoạn là an toàn nếu độ cao của nó ít nhất bằng $C$. Có $Q$ thao tác thuộc bốn loại:

- `1 l r h`: sóng đánh vào các đoạn từ $l$ tới $r$, mỗi độ cao $a_i$ trở thành $\min(a_i, h)$;
- `2 l r`: hỏi tổng độ cao của các đoạn từ $l$ tới $r$;
- `3 l r`: hỏi độ cao lớn nhất của các đoạn từ $l$ tới $r$;
- `4 l r`: chỉ xét các đoạn từ $l$ tới $r$, hỏi số cụm an toàn. Một cụm an toàn là một dãy dài nhất có thể gồm các đoạn an toàn liên tiếp.

**Yêu cầu:** Trả lời các câu hỏi.
