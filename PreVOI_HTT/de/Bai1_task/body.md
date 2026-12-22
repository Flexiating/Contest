Một công ty công nghệ cần xử lí lần lượt $n$ tác vụ theo thứ tự đã cho. Tác vụ thứ $i$ yêu cầu ít nhất $a_i$ GB bộ nhớ trong (RAM) và $b_i$ GB dung lượng lưu trữ (Disk).

Các tác vụ phải được chia thành đúng $k$ lô gồm các tác vụ liên tiếp. Mỗi lô được xử lí trên một máy chủ có cấu hình cố định là $(x, y)$, trong đó $x$ là dung lượng bộ nhớ trong và $y$ là dung lượng lưu trữ. Máy chủ có thể xử lí tác vụ thứ $i$ nếu $a_i \le x$ và $b_i \le y$.

Chi phí thuê một máy chủ cấu hình $(x, y)$ để xử lí một lô là $x + y$, không phụ thuộc vào số lượng tác vụ trong lô. Sau khi hoàn thành lô, máy chủ được trả lại; nếu cần sử dụng cùng cấu hình cho một lô khác, công ty phải thuê lại từ đầu.

Hãy chia $n$ tác vụ thành đúng $k$ lô liên tiếp và lựa chọn cấu hình máy chủ cho từng lô sao cho tất cả các tác vụ đều được xử lí, đồng thời tổng chi phí thuê là nhỏ nhất.
