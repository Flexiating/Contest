// Bảo vệ môi trường - lời giải trâu O((N + M)^2): bỏ từng đỉnh, từng cạnh rồi đếm thành phần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<pair<int, int>> e(m);
    for (auto &[u, v] : e) cin >> u >> v;
    vector<int> c(n + 1), bac(n + 1, 0);
    for (auto [u, v] : e) bac[u]++, bac[v]++;

    auto tp = [&](int dinh, int canh) {
        iota(c.begin(), c.end(), 0);
        int s = n;
        function<int(int)> g = [&](int x) { while (c[x] != x) x = c[x] = c[c[x]]; return x; };
        for (int i = 0; i < m; i++) {
            auto [u, v] = e[i];
            if (i == canh || u == dinh || v == dinh) continue;
            u = g(u), v = g(v);
            if (u != v) c[u] = v, s--;
        }
        return s;
    };

    int goc = tp(0, -1), k = 0, b = 0;
    for (int u = 1; u <= n; u++) if (bac[u]) k += tp(u, -1) - 1 > goc;
    for (int i = 0; i < m; i++) b += tp(0, i) > goc;
    cout << k << ' ' << b << '\n';
}
