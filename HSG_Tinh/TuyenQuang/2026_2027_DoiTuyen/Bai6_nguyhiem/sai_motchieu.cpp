// Sai: coi các con đường là một chiều.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k, s, t;
    cin >> n >> m >> k >> s >> t;
    vector<vector<pair<int, int>>> ke(n + 1);
    vector<int> a = {0};
    for (int i = 0, u, v, w; i < m; i++) cin >> u >> v >> w, ke[u].push_back({v, w}), a.push_back(w);
    sort(a.begin(), a.end());
    a.push_back(-1);
    auto thu = [&](int x) {
        vector<int> d(n + 1, INT_MAX);
        deque<int> h = {s};
        d[s] = 0;
        while (!h.empty()) {
            int u = h.front();
            h.pop_front();
            for (auto [v, w] : ke[u]) if (d[u] + (w > x) < d[v]) d[v] = d[u] + (w > x), w > x ? h.push_back(v) : h.push_front(v);
        }
        return d[t] <= k;
    };
    int l = 0, r = m + 1;
    while (l < r) {
        int g = (l + r) / 2;
        if (thu(a[g])) r = g;
        else l = g + 1;
    }
    cout << a[l] << '\n';
    return 0;
}
