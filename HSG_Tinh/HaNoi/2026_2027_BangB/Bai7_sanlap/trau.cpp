// San lấp mặt bằng - lời giải trâu O(Q * (N + M)): đếm lại sau mỗi lệnh.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, q, theta;
    cin >> n >> m >> q >> theta;

    vector<int> h(n + 1), l(m), r(m), tong(n + 1, 0);

    for (int i = 1; i <= n; i++) cin >> h[i];
    for (int i = 0; i < m; i++) cin >> l[i] >> r[i];

    auto dem = [&]() {
        for (int i = 1; i <= n; i++) tong[i] = tong[i - 1] + (h[i] > 0);

        int soNguoi = 0;

        for (int i = 0; i < m; i++) soNguoi += tong[r[i]] == tong[l[i] - 1];

        return soNguoi;
    };

    int dapAn = dem();

    while (q--) {
        long long y;
        cin >> y;

        int x = (theta == 0 ? y : (y + dapAn) % n + 1);

        h[x]--;
        dapAn = dem();

        cout << dapAn << '\n';
    }

    return 0;
}
