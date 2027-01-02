// Trâu: với mỗi số chặng, thử mọi cặp trạm, O(K * n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;

    vector<long long> x(n), a(n), l(n), r(n);
    for (auto &v : x) cin >> v;
    for (auto &v : a) cin >> v;
    for (int j = 1; j < n; j++) cin >> l[j] >> r[j];

    vector<long long> f(n, -1), g;
    f[0] = 0;
    long long ketQua = -1;

    while (k--) {
        g.assign(n, -1);
        for (int j = 1; j < n; j++) {
            for (int i = 0; i < j; i++) {
                long long d = x[j] - x[i];
                if (f[i] >= 0 && l[j] <= d && d <= r[j]) g[j] = max(g[j], f[i] + a[j]);
            }
        }
        f = g;
        ketQua = max(ketQua, f[n - 1]);
    }

    cout << ketQua << '\n';
    return 0;
}
