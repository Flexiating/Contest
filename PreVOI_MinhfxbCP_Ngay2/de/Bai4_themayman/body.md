Ở hội xuân của trường, ban tổ chức bày một hàng gồm $N$ tấm thẻ, đánh số từ $1$ đến $N$ từ trái sang phải. Trên tấm thẻ thứ $i$ ghi số nguyên dương $a_i$.

Người chơi được chọn một đoạn thẻ liên tiếp từ tấm thứ $l$ đến tấm thứ $r$ $(1 \le l \le r \le N)$. Đoạn thẻ được gọi là **may mắn** nếu tích các số ghi trên các thẻ của đoạn là luỹ thừa bậc $K$ của một số nguyên dương, nghĩa là tồn tại số nguyên dương $x$ sao cho

$$a_l \times a_{l+1} \times \cdots \times a_r = x^K.$$

Lưu ý rằng $1 = 1^K$ cũng là luỹ thừa bậc $K$ của một số nguyên dương.

**Yêu cầu:** Hãy đếm số đoạn thẻ may mắn. Hai đoạn được coi là khác nhau nếu khác nhau ở vị trí đầu hoặc vị trí cuối.
