Cho dãy số nguyên không giảm $a_1 \le a_2 \le \ldots \le a_n$. Lần lượt có $q$ sự kiện thuộc ba loại:

- `1 L R x`: cộng $x$ vào mọi phần tử từ $a_L$ tới $a_R$; sau đó dãy có thể không còn là dãy không giảm;
- `2`: sửa dãy. Xét từ trái sang phải, phần tử nào nhỏ hơn phần tử đứng ngay trước nó thì được tăng lên vừa đủ để bằng phần tử đó. Nếu dãy đang không giảm thì không có gì thay đổi;
- `3 L R`: hỏi tổng $a_L + a_{L+1} + \ldots + a_R$.

**Yêu cầu:** Trả lời các sự kiện loại 3.
