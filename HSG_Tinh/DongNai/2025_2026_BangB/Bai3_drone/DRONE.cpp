// Thiết bị bay - O(N log(tổng))
//
// Với sức chở K cho trước, đi từ trái sang phải và cho mỗi thiết bị phục vụ
// nhiều nhà nhất có thể; gặp nhà không tiếp cận được hoặc hết chỗ thì dùng
// thiết bị mới. K càng lớn thì số thiết bị càng ít, nên chặt nhị phân K.
//
// K phải không nhỏ hơn số gói của nhà cần nhiều nhất. Nếu K rất lớn mà vẫn
// cần hơn M thiết bị, hoặc không có nhà nào tới được, thì in -1.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> a(n);
    vector<int> b(n);

    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;

    long long lonNhat = 0, tong = 0;

    for (int i = 0; i < n; i++) {
        if (b[i] == 1) {
            lonNhat = max(lonNhat, a[i]);
            tong += a[i];
        }
    }

    auto soThietBi = [&](long long k) {
        int dem = 0;
        long long conCho = 0;   // chỗ còn trống của thiết bị đang dùng

        for (int i = 0; i < n; i++) {
            if (b[i] == 0) {
                conCho = 0;
            } else if (a[i] <= conCho) {
                conCho -= a[i];
            } else {
                dem++;
                conCho = k - a[i];
            }
        }

        return dem;
    };

    if (tong == 0 || soThietBi(tong) > m) {
        cout << -1 << '\n';
        return 0;
    }

    long long thap = lonNhat, cao = tong;

    while (thap < cao) {
        long long giua = (thap + cao) / 2;

        if (soThietBi(giua) <= m) cao = giua;
        else                      thap = giua + 1;
    }

    cout << thap << '\n';

    return 0;
}
