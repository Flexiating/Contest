// Trâu: quy hoạch động theo tập khối đã xếp và màu ở đầu phải, O(2^N * N).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;
        vector<array<int, 3>> b(n);
        for (auto &[x, v, y] : b) cin >> x >> v >> y;

        if (n > 20) {
            cout << -1 << '\n';
            continue;
        }

        vector<int> f(1 << n, 0);
        int ketQua = 0;
        f[0] = 30;
        for (int s = 0; s < 1 << n; s++) {
            if (!f[s]) continue;
            int tong = 0;
            for (int i = 0; i < n; i++) if (s >> i & 1) tong += b[i][1];
            ketQua = max(ketQua, tong);
            for (int i = 0; i < n; i++) {
                if (s >> i & 1) continue;
                if (f[s] >> b[i][0] & 1) f[s | 1 << i] |= 1 << b[i][2];
                if (f[s] >> b[i][2] & 1) f[s | 1 << i] |= 1 << b[i][0];
            }
        }
        cout << ketQua << '\n';
    }
    return 0;
}
