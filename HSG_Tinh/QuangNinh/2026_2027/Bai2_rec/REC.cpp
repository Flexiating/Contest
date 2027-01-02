// Chuyển hàng - chặt nhị phân theo thời gian, O(n log T)
//
// Tới phút T, cần cẩu i đã xong min(c_i, (T - s_i) / t_i) đơn vị hàng. Tổng này không giảm theo T, nên tìm được phút nhỏ
// nhất để tổng đạt m bằng chặt nhị phân. Đáp án không vượt quá 10^9 + 10^9 * 10^9.

#include <bits/stdc++.h>
using namespace std;

const long long MAX_T = 1000000000000000000LL + 1000000000LL;

int n;
long long m;
vector<long long> s, t, c;

bool duHang(long long thoiGian) {
    long long tong = 0;

    for (int i = 0; i < n; i++) {
        if (thoiGian > s[i]) tong += min(c[i], (thoiGian - s[i]) / t[i]);
        if (tong >= m) return true;
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    s.resize(n), t.resize(n), c.resize(n);

    for (int i = 0; i < n; i++) cin >> s[i] >> t[i] >> c[i];

    if (!duHang(MAX_T)) {
        cout << -1 << '\n';
        return 0;
    }

    long long thap = 0, cao = MAX_T;
    while (cao - thap > 1) {
        long long giua = (thap + cao) / 2;

        if (duHang(giua)) cao = giua;
        else thap = giua;
    }

    cout << cao << '\n';

    return 0;
}
