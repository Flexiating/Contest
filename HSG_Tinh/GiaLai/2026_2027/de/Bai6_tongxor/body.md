Cho dãy $n$ số nguyên không âm $a_1, a_2, \ldots, a_n$ và $m$ thao tác thuộc hai loại:

- `1 i x`: gán $a_i = x$;
- `2 L R`: với mọi đoạn $[u, v]$ mà $L \le u \le v \le R$, tính XOR của các số $a_u, a_{u+1}, \ldots, a_v$, rồi cộng tất cả các giá trị này lại.

**Yêu cầu:** Trả lời các thao tác loại 2.
