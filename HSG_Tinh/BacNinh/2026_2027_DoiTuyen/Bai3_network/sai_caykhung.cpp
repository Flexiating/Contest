// Sai: luôn nối tất cả các trạm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, m, loai;
    cin >> n >> k >> m >> loai;
    while (k--) cin >> loai;

    vector<array<int, 3>> e(m);
    for (auto &[w, u, v] : e) cin >> u >> v >> w;
    sort(e.begin(), e.end());

    vector<int> g(n + 1);
    iota(g.begin(), g.end(), 0);
    long long tong = 0;
    for (auto [w, u, v] : e) {
        int a = g[u], b = g[v];
        if (a == b) continue;
        tong += w;
        for (int &x : g) if (x == a) x = b;
    }
    cout << tong << '\n';
    return 0;
}
