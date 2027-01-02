// Sai: cho phép hành trình bắt đầu từ địa điểm bất kì.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<pair<int, int>>> ke(n + 1);
    vector<int> bac(n + 1), tt, w = {INT_MAX};
    while (m--) {
        int u, v, d;
        cin >> u >> v >> d;
        ke[u].push_back({v, d}), bac[v]++, w.push_back(d);
    }
    for (int i = 1; i <= n; i++) if (!bac[i]) tt.push_back(i);
    for (size_t i = 0; i < tt.size(); i++) for (auto [v, d] : ke[tt[i]]) if (!--bac[v]) tt.push_back(v);
    sort(w.begin(), w.end());
    int a = 0, b = w.size() - 1;
    while (a < b) {
        int g = (a + b) / 2, x = 0;
        vector<int> f(n + 1);
        for (int u : tt) for (auto [v, d] : ke[u]) if (d <= w[g]) f[v] = max(f[v], f[u] + 1), x = max(x, f[v]);
        if (x >= k) b = g;
        else a = g + 1;
    }
    cout << (w[a] == INT_MAX ? -1 : w[a]) << '\n';
    return 0;
}
