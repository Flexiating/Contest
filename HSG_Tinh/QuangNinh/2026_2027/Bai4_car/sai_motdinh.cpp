// Sai: với mỗi địa điểm chỉ giữ cách đến sớm nhất, không để ý lượng pin còn lại.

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

    vector<bool> xong(n + 1);
    set<tuple<long long, int, int>> h;
    h.insert({0, 1, -a});

    while (!h.empty()) {
        auto [x, u, p] = *h.begin();
        p = -p;
        h.erase(h.begin());
        if (xong[u]) continue;
        xong[u] = true;
        if (u == n) return cout << x << '\n', 0;
        for (auto [v, w] : ke[u]) {
            if (w <= p) h.insert({x + w, v, -(p - w)});
            else if (w <= a && t[u] >= 0) h.insert({x + w + t[u] * (w - p), v, 0});
        }
    }

    cout << -1 << '\n';
    return 0;
}
