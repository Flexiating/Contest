// Trâu: f[c][v] = mức nguy hiểm nhỏ nhất khi tới v và đã dùng c lệnh, cập nhật tới khi không đổi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, s, t;
    cin >> n >> m >> k >> s >> t;
    vector<array<int, 3>> e(m);
    for (auto &[u, v, w] : e) cin >> u >> v >> w;
    vector<vector<int>> f(k + 1, vector<int>(n + 1, 2e9));
    for (int c = 0; c <= k; c++) {
        f[c][s] = 0;
        for (bool doi = true; doi;) {
            doi = false;
            for (auto [u, v, w] : e) for (int lan = 0; lan < 2; lan++, swap(u, v)) {
                int x = max(f[c][u], w);
                if (c) x = min({x, f[c - 1][u], f[c - 1][v]});
                if (x < f[c][v]) f[c][v] = x, doi = true;
            }
        }
    }
    cout << (f[k][t] == 2e9 ? -1 : f[k][t]) << '\n';
    return 0;
}
