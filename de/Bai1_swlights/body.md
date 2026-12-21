Khuôn viên một trường học có $n$ toà nhà và $m$ hành lang. Mỗi hành lang nối hai toà nhà khác nhau, giữa hai toà nhà bất kỳ có không quá một hành lang.

Mỗi toà nhà có một bóng đèn, ở trạng thái bật hoặc tắt. Ban đầu mọi đèn đều tắt. Trong một **thao tác**, người vận hành đặt đèn của một toà nhà sang trạng thái bật hoặc tắt. Bấm "bật" khi đèn đang bật, hoặc bấm "tắt" khi đèn đang tắt, vẫn là thao tác hợp lệ và không làm thay đổi gì.

Mỗi hành lang cũng có một bóng đèn, ban đầu tắt, thay đổi **tự động**: sau mỗi thao tác, nếu hai toà nhà mà hành lang nối có cùng trạng thái thì đèn hành lang chuyển sang đúng trạng thái đó; ngược lại đèn hành lang giữ nguyên. Nói cách khác, sau mỗi thao tác:

- hai toà nhà đều tắt thì đèn hành lang tắt;
- hai toà nhà đều bật thì đèn hành lang bật;
- một toà bật, một toà tắt thì đèn hành lang giữ nguyên trạng thái.

Ban giám hiệu đã định sẵn trạng thái cần đạt của mọi toà nhà và mọi hành lang. Hãy kiểm tra xem người vận hành có thể đạt được cấu hình đó sau một số thao tác (có thể bằng $0$) hay không. Nếu có, hãy đưa ra một dãy thao tác bất kỳ như vậy.
