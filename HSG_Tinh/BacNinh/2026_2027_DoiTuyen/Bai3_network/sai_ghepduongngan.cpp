// Sai: tìm cây khung nhỏ nhất trên khoảng cách ngắn nhất giữa các trạm cần nối, không dùng chung trạm trung gian.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, m, loai;
    cin >> n >> k >> m >> loai;

    vector<int> can(n + 1, loai == 2);
    can[0] = 0;
    for (int i = 0; i < k; i++) {
        int u;
        cin >> u;
        can[u] = loai == 1;
    }

    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, 1e12));
    for (int i = 0; i <= n; i++) d[i][i] = 0;
    while (m--) {
        long long u, v, w;
        cin >> u >> v >> w;
        d[u][v] = min(d[u][v], w), d[v][u] = d[u][v];
    }
    for (int t = 1; t <= n; t++) for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][t] + d[t][j]);

    vector<int> ds;
    for (int i = 1; i <= n; i++) if (can[i]) ds.push_back(i);
    vector<long long> gan(ds.size(), 1e12);
    vector<bool> roi(ds.size());
    gan[0] = 0;
    long long tong = 0;
    for (size_t x = 0; x < ds.size(); x++) {
        int t = -1;
        for (size_t i = 0; i < ds.size(); i++) if (!roi[i] && (t < 0 || gan[i] < gan[t])) t = i;
        roi[t] = true, tong += gan[t];
        for (size_t i = 0; i < ds.size(); i++) if (!roi[i]) gan[i] = min(gan[i], d[ds[t]][ds[i]]);
    }
    cout << tong << '\n';
    return 0;
}
