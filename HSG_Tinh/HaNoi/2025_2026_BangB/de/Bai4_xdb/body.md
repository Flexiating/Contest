Cho xâu $S$ gồm các chữ cái thường. Các chữ `a`, `e`, `i`, `o`, `u` là nguyên âm, các chữ còn lại là phụ âm.

Với một xâu con gồm các kí tự liên tiếp, gọi $X$ là tổng mã ASCII của các nguyên âm, $Y$ là tổng mã ASCII của các phụ âm trong đó. Xâu con là **đặc biệt** nếu:

- có ít nhất một nguyên âm và ít nhất một phụ âm;
- $0 \le X - Y \le K$;
- mọi nguyên âm đứng về một phía so với mọi phụ âm, tức là nguyên âm đứng hết trước phụ âm hoặc đứng hết sau phụ âm.

**Yêu cầu:** Đếm số xâu con đặc biệt. Hai xâu con ở vị trí khác nhau được tính là khác nhau.
