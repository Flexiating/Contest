Có $N$ cảm biến xếp thành hàng, cảm biến $i$ có chỉ số $A_i$. Độ cộng hưởng của một nhóm cảm biến là ước chung lớn nhất của các chỉ số trong nhóm. Có $Q$ thao tác thuộc hai loại:

- `1 L R X`: cộng $X$ vào chỉ số của mọi cảm biến từ $L$ tới $R$;
- `2 L R`: xét các cảm biến từ $L$ tới $R$, được **bỏ đi không quá một** cảm biến, tìm độ cộng hưởng lớn nhất của nhóm còn lại. Nếu $L = R$ thì không bỏ, kết quả là $A_L$.

**Yêu cầu:** Trả lời mọi thao tác loại 2.
