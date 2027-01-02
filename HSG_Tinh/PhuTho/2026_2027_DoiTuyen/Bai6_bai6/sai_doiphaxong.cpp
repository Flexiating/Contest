// Sai: robot chỉ bắt đầu đi tới một thành phố sau khi lá chắn của thành phố đó đã bị phá.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<array<int, 2>>> ke(n + 1), vao(n + 1);
    for (int i = 0, u, v, w; i < m; i++) cin >> u >> v >> w, ke[u].push_back({v, w}), vao[v].push_back({u, w});
    vector<int> c(n + 1);
    vector<vector<int>> bv(n + 1);
    for (int v = 1; v <= n; v++) {
        cin >> c[v];
        for (int i = 0, u; i < c[v]; i++) cin >> u, bv[u].push_back(v);
    }
    vector<long long> d(n + 1, 4e18);
    vector<bool> x(n + 1);
    priority_queue<pair<long long, int>> h;
    h.push({0, 1}), d[1] = 0;
    while (!h.empty()) {
        auto [t, u] = h.top();
        h.pop(), t = -t;
        if (x[u]) continue;
        x[u] = true;
        if (u == n) return cout << t << '\n', 0;
        for (auto [v, w] : ke[u]) if (!c[v] && t + w < d[v]) d[v] = t + w, h.push({-d[v], v});
        for (int v : bv[u]) if (!--c[v]) for (auto [y, w] : vao[v]) if (x[y] && t + w < d[v]) d[v] = t + w, h.push({-d[v], v});
    }
    return 0;
}
