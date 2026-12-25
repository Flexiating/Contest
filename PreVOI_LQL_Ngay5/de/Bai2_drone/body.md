Trung tâm VT đang tập trung nghiên cứu về Drone, họ đang có một hệ thống điều khiển Drone hoạt động trong một môi trường thử nghiệm được mô phỏng bởi bảng kích thước $N \times M$. Mỗi ô của bảng được biểu diễn bằng:

- `0`: vùng hoạt động an toàn;
- `1`: vùng cấm, drone không được đi vào.

Drone được điều khiển thông qua một chuỗi lệnh không rỗng, mỗi lệnh yêu cầu Drone thực hiện một trong bốn kiểu di chuyển cơ bản sau:

- Di chuyển lên trên: từ vị trí $(r, c)$ sang $(r-1, c)$ nếu ô đó nằm trong phạm vi bảng và có giá trị `0`.
- Di chuyển xuống dưới: từ $(r, c)$ sang $(r+1, c)$ nếu hợp lệ.
- Di chuyển sang trái: từ $(r, c)$ sang $(r, c-1)$ nếu hợp lệ.
- Di chuyển sang phải: từ $(r, c)$ sang $(r, c+1)$ nếu hợp lệ.

Nếu trong quá trình thực thi, có một bước di chuyển khiến Drone ra khỏi phạm vi bảng hoặc đi vào ô `1`, hệ thống xem đó là lỗi vận hành.

Chuỗi lệnh ban đầu không được thực thi trực tiếp. Nó được đưa vào một mô-đun xử lý trung gian chịu trách nhiệm phân tích, gom lệnh, lập lịch thực thi và đồng bộ với các mô-đun khác của hệ thống.

Do tác động của nhiễu tín hiệu, trễ đồng bộ, điều chỉnh ưu tiên động và các cơ chế phân phối lại tải, mô-đun này không đảm bảo giữ nguyên thứ tự ban đầu của các lệnh. Tuy nhiên, số lượng của mỗi loại lệnh vẫn được giữ nguyên. Hệ thống có thể xuất ra **bất kỳ hoán vị nào** của chuỗi lệnh ban đầu. Vì vậy, Drone phải sẵn sàng thực thi mọi chuỗi lệnh thu được bằng việc xáo trộn tự động này.

Một chuỗi lệnh được xem là **an toàn** nếu tồn tại một ô bắt đầu chứa `0` sao cho, bất kể hệ thống tạo ra hoán vị nào của chuỗi lệnh, Drone vẫn thực hiện toàn bộ các bước mà không gây lỗi.

**Yêu cầu:** Hãy tính số chuỗi lệnh không rỗng thỏa mãn điều kiện trên. In ra kết quả theo modulo $998244353$.
