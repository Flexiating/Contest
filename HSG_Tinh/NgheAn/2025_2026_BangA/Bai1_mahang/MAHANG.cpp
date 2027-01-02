// Mã hàng hoá - tìm kiếm nhị phân, O(log)
//
// Trong các mã từ 1 tới x, số sản phẩm tốt là x - x/a - x/b + x/bcnn(a, b). Số này không giảm
// theo x nên tìm được x nhỏ nhất có đủ N sản phẩm tốt.
//
// Trường hợp nhiều sản phẩm lỗi nhất là a = 2, b = 3: còn 1/3 số mã, nên đáp án không quá
// khoảng 3 * 10^18.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long a, b, n;
    cin >> a >> b >> n;

    long long bcnn = a / __gcd(a, b) * b;
    long long trai = 0, phai = 4000000000000000000LL;

    while (phai - trai > 1) {
        long long x = trai + (phai - trai) / 2;
        long long tot = x - x / a - x / b + x / bcnn;

        if (tot >= n)
            phai = x;
        else
            trai = x;
    }

    cout << phai << endl;

    return 0;
}
