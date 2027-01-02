// Đặt vật cản - lời giải trâu O(K^2 * N * M): thử mọi cặp ô.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m;

    vector<vector<long long>> a(n, vector<long long>(m));
    for (auto &h : a) for (auto &x : h) cin >> x;

    cin >> k;
    vector<pair<int, int>> c(k);
    for (auto &[x, y] : c) cin >> x >> y, x--, y--;

    long long kq = 4e18;

    for (int p = 0; p < k; p++) {
        for (int q = p + 1; q < k; q++) {
            vector<vector<long long>> f(n, vector<long long>(m, -1));

            for (int i = 0; i < n; i++) {
                for (int j = 0; j < m; j++) {
                    if (a[i][j] == -1 || make_pair(i, j) == c[p] || make_pair(i, j) == c[q]) continue;

                    long long t = (i + j == 0 ? 0 : -1);
                    if (i) t = max(t, f[i - 1][j]);
                    if (j) t = max(t, f[i][j - 1]);
                    if (t >= 0) f[i][j] = t + a[i][j];
                }
            }

            kq = min(kq, f[n - 1][m - 1]);
        }
    }

    cout << kq << '\n';
}
