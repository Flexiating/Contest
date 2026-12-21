An muốn chọn điểm đến tiếp theo trong $M$ địa điểm, đánh số từ $1$ đến $M$, nên đã hỏi ý kiến $N$ người bạn. Với mỗi địa điểm $j$, bạn thứ $i$ cho biết mình thích ($1$) hay không thích ($0$) địa điểm đó.

An chọn một tập con khác rỗng $S$ các bạn và chỉ nghe theo họ, bằng thuật toán sau:

- Lần lượt xét các địa điểm $j = 1, 2, \ldots, M$. Ở địa điểm $j$, trong các bạn còn lại trong $S$, so sánh nhóm thích và nhóm không thích địa điểm $j$: nhóm ít người hơn bị loại khỏi $S$. Nếu hai nhóm bằng nhau, nhóm **thích** được giữ lại và nhóm không thích bị loại.
- Sau khi xét xong $M$ địa điểm, mọi bạn còn lại trong $S$ có cùng một dãy ý kiến, và An dùng dãy ý kiến đó.

Với mỗi bạn $i$, hãy đếm số tập $S$ chứa bạn $i$ sao cho bạn $i$ vẫn còn trong $S$ khi thuật toán kết thúc. Vì kết quả có thể rất lớn, hãy in theo modulo số nguyên tố $MOD$.
