Có $N$ ngọn núi xếp thành hàng từ trái sang phải, núi $i$ cao $H_i$, trên đỉnh mỗi núi có một ngôi làng. Mỗi núi rộng một đơn vị nên một đơn vị nước đọng lại làm cột đó cao thêm một.

Một trận mưa đổ $W$ đơn vị nước xuống núi $1$. Nước chỉ chảy xuống thấp hoặc sang phải: nước ở một cột chảy sang cột bên phải nếu cột bên phải không cao hơn (tính cả nước đã đọng), nếu không thì đọng lại. Nước chảy qua núi $N$ thì mất đi. Ngôi làng bị ngập nếu có nước chảy qua hoặc đọng lại trên đó.

Trước trận mưa, chính quyền có $K$ đô la, mỗi đô la nâng một ngọn núi tuỳ chọn thêm một đơn vị độ cao.

**Yêu cầu:** Với mỗi trận mưa trong $Q$ trận, tìm số làng bị ngập ít nhất khi dùng tiền hợp lí. Các trận mưa độc lập: trận nào cũng bắt đầu từ các độ cao ban đầu và có đủ $K$ đô la.
