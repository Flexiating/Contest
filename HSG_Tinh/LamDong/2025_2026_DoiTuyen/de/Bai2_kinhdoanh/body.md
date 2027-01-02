Thành phố có $n$ phường nối với nhau bằng $n - 1$ con đường hai chiều, từ phường nào cũng đi được tới mọi phường khác. Một chuỗi cà phê đã có chi nhánh ở $m$ phường và sẽ mở thêm đúng một chi nhánh ở một phường chưa có.

Khoảng cách giữa hai phường là số con đường ít nhất phải đi. Sau khi mở thêm, với mỗi phường chưa có chi nhánh, xét khoảng cách từ đó tới chi nhánh gần nhất. Gọi $s$ là số lớn nhất trong các khoảng cách này; nếu mọi phường đều có chi nhánh thì $s = 0$.

**Yêu cầu:** Chọn phường để mở chi nhánh mới sao cho $s$ nhỏ nhất.
