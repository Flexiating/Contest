Một vùng nông nghiệp có $N$ hồ chứa nước, đánh số từ $1$ đến $N$. Hồ $1$ là hồ đầu nguồn. Mỗi hồ $v$ $(2 \le v \le N)$ nhận nước qua một con kênh dẫn từ hồ $p_v$, với $p_v < v$. Hiện tại đáy hồ $v$ có độ cao $a_v$ mét so với mực nước biển (độ cao âm nghĩa là thấp hơn mực nước biển).

Nước chỉ tự chảy được từ hồ $p_v$ sang hồ $v$ nếu đáy hồ $p_v$ cao hơn đáy hồ $v$ ít nhất $d_v$ mét. Với độ cao hiện tại, có thể nhiều con kênh chưa chảy được, nên người ta phải đào sâu hoặc đắp cao đáy một số hồ. Thay đổi độ cao đáy hồ $v$ đi $1$ mét (đào hoặc đắp) tốn $w_v$ triệu đồng.

Gọi $h_v$ là độ cao đáy hồ $v$ sau khi cải tạo, $h_v$ là số nguyên tuỳ ý (có thể âm). Cần có $h_{p_v} \ge h_v + d_v$ với mọi $2 \le v \le N$. Tổng chi phí cải tạo là

$$\sum_{v=1}^{N} w_v \times \lvert h_v - a_v \rvert.$$

**Yêu cầu:** Hãy tính tổng chi phí nhỏ nhất để nước tự chảy được qua mọi con kênh.
