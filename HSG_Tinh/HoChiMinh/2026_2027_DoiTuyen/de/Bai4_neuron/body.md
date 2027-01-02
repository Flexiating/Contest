Một mạng nơ-ron có $L$ tầng, tầng $i$ có $N_i$ nơ-ron; tầng $1$ là đầu vào, tầng $L$ là đầu ra. Mỗi nơ-ron ở trạng thái $1$ (bật) hoặc $0$ (tắt). Mỗi nơ-ron $u$ của tầng $i$ nối tới mọi nơ-ron $v$ của tầng $i + 1$ với trọng số $W_i(u, v)$ bằng $1$ hoặc $-1$.

Trạng thái tầng $1$ do ta chọn. Từ tầng thứ hai trở đi, nơ-ron $v$ bật khi tổng trọng số từ các nơ-ron **đang bật** của tầng trước tới $v$ lớn hơn hoặc bằng $1$; ngược lại nó tắt.

**Yêu cầu:** Tìm số nơ-ron đầu vào ít nhất cần bật để có ít nhất $K$ nơ-ron đầu ra bật.
