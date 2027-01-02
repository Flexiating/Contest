// Sai: mỗi khi sạc đều sạc tới đầy pin.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, a;
    cin >> n >> m >> a;

    vector<long long> t(n + 1);
    for (int i = 1; i <= n; i++) cin >> t[i];

    vector<vector<pair<int, int>>> ke(n + 1);
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w}), ke[v].push_back({u, w});
    }

    vector<vector<long long>> d(n + 1, vector<long long>(a + 1, 4e18));
    set<tuple<long long, int, int>> h;
    d[1][a] = 0, h.insert({0, 1, a});

    while (!h.empty()) {
        auto [x, u, p] = *h.begin();
        h.erase(h.begin());
        if (x != d[u][p]) continue;
        if (u == n) return cout << x << '\n', 0;
        if (t[u] >= 0 && p < a && x + t[u] * (a - p) < d[u][a]) d[u][a] = x + t[u] * (a - p), h.insert({d[u][a], u, a});
        for (auto [v, w] : ke[u]) if (w <= p && x + w < d[v][p - w]) d[v][p - w] = x + w, h.insert({x + w, v, p - w});
    }

    cout << -1 << '\n';
    return 0;
}
