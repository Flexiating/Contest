// Đếm hoa đăng - bội chung nhỏ nhất, O(log)
//
// Hai đèn cùng sáng ở các thời điểm là bội chung của a và b, lần đầu tiên là BCNN(a, b). Chia trước khi nhân để không tràn
// số, vì a * b có thể lớn tới 10^24.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b;
    cin >> a >> b;

    cout << a / __gcd(a, b) * b << '\n';

    return 0;
}
