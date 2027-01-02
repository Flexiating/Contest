// Sai: bỏ qua các lá chắn, chỉ tìm đường đi ngắn nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 0, u, v, w; i < m; i++) cin >> u >> v >> w, ke[u].push_back({v, w});
    vector<long long> d(n + 1, 4e18);
    set<pair<long long, int>> s = {{d[1] = 0, 1}};
    while (!s.empty()) {
        int u = s.begin()->second;
        s.erase(s.begin());
        for (auto [v, w] : ke[u]) if (d[u] + w < d[v]) s.erase({d[v], v}), d[v] = d[u] + w, s.insert({d[v], v});
    }
    cout << d[n] << '\n';
    return 0;
}
