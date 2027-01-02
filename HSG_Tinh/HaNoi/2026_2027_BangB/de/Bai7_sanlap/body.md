Một khu đất có $N$ lô xếp thành hàng, lô $i$ cao hơn mặt chuẩn $H_i$ đơn vị. Có $M$ nhà đầu tư, người thứ $j$ chỉ nhận đất khi **mọi** lô từ $L_j$ tới $R_j$ đều có độ cao $0$.

Máy xúc thực hiện $Q$ lệnh. Mỗi lệnh hạ độ cao của một lô $x$ đi $1$ đơn vị (bảo đảm lúc đó $H_x > 0$).

Lô $x$ của mỗi lệnh được cho qua số $y$ và tham số $\theta$:

- nếu $\theta = 0$ thì $x = y$;
- nếu $\theta = 1$ thì $x = (y + T) \bmod N + 1$, trong đó $T$ là số nhà đầu tư nhận đất ngay trước lệnh này (trước lệnh đầu tiên, $T$ tính theo độ cao ban đầu).

**Yêu cầu:** Sau mỗi lệnh, cho biết có bao nhiêu nhà đầu tư nhận đất.
