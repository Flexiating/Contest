// Sai: tìm đường có độ nguy hiểm nhỏ nhất khi không dùng lệnh, rồi bỏ k cạnh lớn nhất trên chính đường đó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, s, t;
    cin >> n >> m >> k >> s >> t;
    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 0, u, v, w; i < m; i++) cin >> u >> v >> w, ke[u].push_back({v, w}), ke[v].push_back({u, w});
    vector<int> d(n + 1, INT_MAX), cha(n + 1), cc(n + 1);
    set<pair<int, int>> h = {{d[s] = 0, s}};
    while (!h.empty()) {
        int u = h.begin()->second;
        h.erase(h.begin());
        for (auto [v, w] : ke[u]) if (max(d[u], w) < d[v]) h.erase({d[v], v}), d[v] = max(d[u], w), cha[v] = u, cc[v] = w, h.insert({d[v], v});
    }
    if (d[t] == INT_MAX) return cout << -1 << '\n', 0;
    vector<int> c;
    for (int u = t; u != s; u = cha[u]) c.push_back(cc[u]);
    sort(c.rbegin(), c.rend());
    cout << (k < (int)c.size() ? c[k] : 0) << '\n';
    return 0;
}
