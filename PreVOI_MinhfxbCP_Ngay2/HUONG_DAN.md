# PreVOI MinhfxbCP ngày 2: hướng dẫn giải

Mỗi bài có 5 subtask. Trong thư mục của bài, `sub1.cpp` tới `sub4.cpp` là code mẫu cho subtask 1 đến 4, `<TEN>.cpp` là lời giải đầy đủ (subtask 5). Mọi code đều có chú thích.

Đề, test và lời giải do AI (Claude) soạn. Ý tưởng có thể trùng với các bài đã có ở nơi khác.

## Bài 4. Thẻ may mắn (THEMAYMAN)

**Nhận xét chung.** Một số là luỹ thừa bậc K khi và chỉ khi số mũ của mọi thừa số nguyên tố đều chia hết cho K. Vì vậy không cần tính tích (rất lớn), chỉ cần theo dõi số mũ theo modulo K.

| Subtask | Cách làm | Độ phức tạp |
|---|---|---|
| 1 | Duyệt mọi đoạn, cộng số mũ từng thừa số nguyên tố từ đầu | O(N³) |
| 2 | Cố định `l`, tăng `r`, giữ `bad` = số nguyên tố có số mũ không chia hết cho K | O(N² log A) |
| 3 | Chỉ có 2, 3, 5, 7: lưu bộ 4 số mũ của tiền tố vào `map`, đếm cặp giống nhau | O(N log N) |
| 4 | K = 2: gán số ngẫu nhiên 64 bit cho mỗi số nguyên tố rồi XOR (chẵn lần thì triệt tiêu) | O(N log N) |
| 5 | Thay XOR bằng tổng `e_p · R_p` modulo 2⁶¹ − 1, với `e_p` đã lấy dư cho K | O(N log N) |

**Từ subtask 3 lên 5.** Đoạn [l, r] may mắn khi và chỉ khi véctơ số mũ (mod K) của tiền tố r bằng của tiền tố l − 1. Véctơ quá dài để lưu, nhưng mỗi bước chỉ có nhiều nhất 7 thành phần thay đổi, nên mã băm của nó cập nhật được ngay.

**Lỗi hay gặp:** đáp án tới khoảng 2·10¹⁰ (phải dùng 64 bit); quên lấy dư `e_p` trước khi băm; mã băm 32 bit bị trùng; quên tiền tố rỗng.

## Bài 5. Phát sóng trực tiếp (PHATSONG)

**Nhận xét chung.** Trên đường đi u–v đặt L = max l, R = min r. Cặp (u, v) đạt yêu cầu khi và chỉ khi R − L ≥ K.

| Subtask | Cách làm | Độ phức tạp |
|---|---|---|
| 1 | Với mỗi cặp, đi ngược lên tổ tiên chung | O(N³) |
| 2 | Từ mỗi đỉnh duyệt cây, mang theo (L, R) | O(N²) |
| 3 | Đường thẳng: hai con trỏ và hai hàng đợi đơn điệu | O(N) |
| 4 | Duyệt thời điểm bắt đầu t, đếm cặp liên thông bằng DSU, rồi trừ phần đếm lặp | O(20·N·α(N)) |
| 5 | Phân rã trọng tâm và đếm phần bù | O(N log² N) |

**Subtask 4.** Các t hợp lệ của một cặp là một đoạn số nguyên liên tiếp, nên (số t hợp lệ) − (số cặp t, t+1 cùng hợp lệ) = 1. Cộng trên mọi cặp: đáp án = Σ cặp(t) − Σ cặp(t và t+1).

**Subtask 5.** Tại trọng tâm c, mỗi đỉnh v có (L_v, R_v) trên đường c–v; bỏ các đỉnh có R_v − L_v < K. Cặp (u, v) hỏng nếu R_u − L_v < K hoặc R_v − L_u < K. Hai điều này **không thể cùng xảy ra**, vì cộng lại sẽ có (R_u − L_u) + (R_v − L_v) < 2K. Vậy số cặp hỏng bằng đúng số cặp có thứ tự (i, j) với R_i < L_j + K, đếm được bằng cách sắp xếp và hai con trỏ, không cần cây chỉ số. Nhớ trừ các cặp cùng cây con.

**Lỗi hay gặp:** sai dấu ở biên R − L = K; đệ quy sâu 10⁵ tầng; đáp án vượt kiểu int.

## Bài 6. Kênh tưới (KENHTUOI)

**Đổi biến.** Gọi D(v) là tổng d trên đường từ hồ 1 tới v, đặt a'(v) = a(v) + D(v), h'(v) = h(v) + D(v). Điều kiện trở thành h'(cha) ≥ h'(con), chi phí không đổi.

| Subtask | Cách làm | Độ phức tạp |
|---|---|---|
| 1 | Luôn có phương án tối ưu mà mỗi h' bằng một a' nào đó: thử hết | O(N^N) |
| 2 | f[v][j] = chi phí cây con v khi h'(v) = giá trị thứ j; dùng min tiền tố của các con | O(N²) |
| 3 | Đường thẳng: slope trick với một heap | O(N log N) |
| 4 | w = 1: đẩy a' hai lần, lấy ra số lớn nhất; gộp heap nhỏ vào heap lớn | O(N log² N) |
| 5 | Như trên, mỗi điểm gãy kèm trọng số | O(N log² N) |

**Slope trick.** Gọi g_v(x) là chi phí nhỏ nhất của cây con v khi h'(v) ≤ x. Hàm này lồi và không tăng, nên chỉ cần lưu các điểm gãy trong heap max.
1. Cộng hàm của các con: gộp các heap.
2. Cộng w·|x − a'|: thêm điểm gãy (a', 2w). Hệ số góc ngoài cùng bên phải thành +w.
3. Lấy min tiền tố: san phẳng phần đi lên bằng cách lấy các điểm gãy lớn nhất ra cho đủ tổng trọng số w; điểm gãy cuối có thể chỉ lấy một phần.
4. Chi phí nhỏ nhất tăng thêm Σ(trọng số lấy ra · vị trí) − w·a'.

**Lỗi hay gặp:** gộp heap không so kích thước (O(N²) trên cây sâu róm); lấy cả điểm gãy cuối; đáp án cỡ 10¹⁷ cần 64 bit.
