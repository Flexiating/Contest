Một mê cung có $n$ phòng. Từ phòng $i$ chỉ có một lối đi một chiều tới phòng $f_i$, đi hết $w_i$ phút ($f_i$ có thể bằng $i$). Phòng $i$ có phần thưởng $a_i$. Có $q$ thao tác thuộc năm loại:

- `1 u v`: hai người đứng ở phòng $u$ và phòng $v$, mỗi lượt cả hai cùng đi qua một lối. Sau ít nhất bao nhiêu lượt thì hai người ở cùng một phòng? Ghi $-1$ nếu không bao giờ gặp nhau;
- `2 u k`: một người đi $k$ lối liên tiếp từ phòng $u$. Người đó tới phòng nào và đi hết bao nhiêu phút?
- `3 u k`: tìm phần thưởng lớn nhất trong $k$ phòng đầu tiên trên hành trình xuất phát từ phòng $u$, kể cả phòng $u$;
- `4 v k`: đếm số phòng $x$ mà đi từ $x$ thì tới được phòng $v$ sau không quá $k$ lối, kể cả $x = v$;
- `5 x c`: gán phần thưởng của phòng $x$ bằng $c$.

**Yêu cầu:** Trả lời các thao tác loại $1$ tới loại $4$.
