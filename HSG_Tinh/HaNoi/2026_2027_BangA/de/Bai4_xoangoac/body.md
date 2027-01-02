Một chuỗi ngoặc là **đúng** nếu nó rỗng, hoặc ghép được mỗi dấu `(` với một dấu `)` đứng sau nó theo quy tắc viết ngoặc thông thường. Ví dụ `(())` và `()()` là đúng, còn `)(` và `(()` thì không.

Cho chuỗi $S$ gồm $N$ dấu ngoặc `(` và `)`, đánh số từ $1$.

**Yêu cầu:** Đếm số cặp $(L, R)$ với $1 \le L \le R \le N$ sao cho sau khi xoá các kí tự từ vị trí $L$ tới vị trí $R$, phần còn lại ghép liền nhau là một chuỗi ngoặc đúng.
