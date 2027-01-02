// Trâu: thử mọi tập dây được sửa.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, m, loai;
    cin >> n >> k >> m >> loai;

    vector<bool> chinh(n + 1);
    for (int i = 0; i < k; i++) {
        int u;
        cin >> u;
        chinh[u] = true;
    }
    vector<array<int, 3>> e(m);
    for (auto &[u, v, w] : e) cin >> u >> v >> w;

    if (m > 20) {
        cout << -1 << '\n';
        return 0;
    }

    long long kq = 4e18;
    for (int s = 0; s < 1 << m; s++) {
        vector<int> g(n + 1);
        iota(g.begin(), g.end(), 0);
        long long tong = 0;
        for (int i = 0; i < m; i++) {
            if (!(s >> i & 1)) continue;
            tong += e[i][2];
            int a = g[e[i][0]], b = g[e[i][1]];
            for (int &x : g) if (x == a) x = b;
        }
        set<int> nhom;
        for (int u = 1; u <= n; u++) if (chinh[u] == (loai == 1)) nhom.insert(g[u]);
        if (nhom.size() == 1) kq = min(kq, tong);
    }

    cout << kq << '\n';
    return 0;
}
