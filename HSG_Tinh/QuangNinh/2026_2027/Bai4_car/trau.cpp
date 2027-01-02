// Trâu: lặp cập nhật mọi trạng thái (địa điểm, pin) tới khi không còn gì thay đổi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, a;
    cin >> n >> m >> a;

    vector<long long> t(n + 1);
    for (int i = 1; i <= n; i++) cin >> t[i];

    vector<array<int, 3>> canh(m);
    for (auto &[u, v, w] : canh) cin >> u >> v >> w;

    const long long INF = 4e18;
    vector<vector<long long>> d(n + 1, vector<long long>(a + 1, INF));
    d[1][a] = 0;

    for (bool doi = true; doi;) {
        doi = false;

        auto giam = [&](long long &x, long long y) {
            if (y < x) x = y, doi = true;
        };

        for (int u = 1; u <= n; u++) {
            for (int p = 0; p < a; p++) if (t[u] >= 0 && d[u][p] < INF) giam(d[u][p + 1], d[u][p] + t[u]);
        }

        for (auto [u, v, w] : canh) {
            for (int p = w; p <= a; p++) {
                if (d[u][p] < INF) giam(d[v][p - w], d[u][p] + w);
                if (d[v][p] < INF) giam(d[u][p - w], d[v][p] + w);
            }
        }
    }

    long long ketQua = *min_element(d[n].begin(), d[n].end());
    cout << (ketQua == INF ? -1 : ketQua) << '\n';
    return 0;
}
