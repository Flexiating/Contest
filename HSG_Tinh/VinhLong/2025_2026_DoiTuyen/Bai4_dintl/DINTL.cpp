// In tài liệu - tìm kiếm nhị phân theo thời gian
//
// Trong thời gian t, máy i in được t / a_i (lấy phần nguyên) tài liệu. Số tài liệu
// không giảm khi t tăng, nên tìm nhị phân t nhỏ nhất để in đủ T tài liệu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long soTaiLieu;
    int n;
    cin >> soTaiLieu >> n;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    auto inDu = [&](long long thoiGian) {
        long long tong = 0;

        for (long long x : a) tong += thoiGian / x;
        return tong >= soTaiLieu;
    };

    // Giao hết cho một máy thì chắc chắn xong trong thời gian này.
    long long thap = 0, cao = soTaiLieu * a[0];

    while (cao - thap > 1) {
        long long giua = (thap + cao) / 2;

        if (inDu(giua)) cao = giua;
        else thap = giua;
    }

    cout << cao << endl;

    return 0;
}
