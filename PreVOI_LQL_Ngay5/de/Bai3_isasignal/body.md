Cơ quan không gian quốc tế ISA đang vận hành một chuỗi gồm $n$ trạm phát tín hiệu vệ tinh đặt liên tiếp dọc theo quỹ đạo Trái Đất. Mỗi trạm thứ $i$ có thể phát sóng với một mức cường độ $a_i$. Do giới hạn phần cứng, mức cường độ này phải nằm trong khoảng $1 \le a_i \le b_i$.

Vì các trạm đứng sát nhau và tín hiệu của chúng có thể ảnh hưởng lẫn nhau, sự khác biệt cường độ giữa hai trạm liền kề không được vượt quá ngưỡng cho phép. Cụ thể, với mọi $1 \le i \le n-1$, hai trạm $i$ và $i+1$ phải thoả $|a_i - a_{i+1}| \le d_i$.

Trước khi hệ thống được kích hoạt, trung tâm điều khiển gửi xuống:

- Một hoán vị $p_1, p_2, \dots, p_n$ của các số từ $1$ đến $n$, biểu thị thứ tự mà các trạm phải được điều chỉnh.
- Một dãy chỉ thị $x_1, x_2, \dots, x_n$, trong đó $x_i = 1$ nghĩa là đặt trạm $p_i$ ở mức thấp nhất có thể, $x_i = 0$ nghĩa là đặt trạm $p_i$ ở mức cao nhất có thể.

Khi bạn lần lượt điều chỉnh các trạm theo đúng thứ tự trong dãy $p$, mỗi trạm phải được đặt vào giá trị cực biên (nhỏ nhất hoặc lớn nhất tương ứng với chỉ thị), nhưng vẫn phải đảm bảo rằng các trạm chưa xử lý vẫn còn khả năng nhận một giá trị hợp lệ để toàn bộ hệ thống có thể thoả mãn mọi điều kiện.

**Yêu cầu:** Với mỗi test, hãy tìm các giá trị $a_1, a_2, \dots, a_n$ thoả mãn:

- $1 \le a_i \le b_i$;
- $|a_i - a_{i+1}| \le d_i$;
- khi xử lý trạm theo thứ tự $p_1, p_2, \dots, p_n$: nếu $x_i = 1$ thì $a_{p_i}$ phải được đặt nhỏ nhất có thể, nếu $x_i = 0$ thì $a_{p_i}$ phải được đặt lớn nhất có thể.
