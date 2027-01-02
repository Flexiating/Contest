// SAI: chỉ xét đặt kho ngay tại một cửa hàng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, m;
    cin >> n >> k >> m;
    vector<int> s(k);
    for (int &x : s) cin >> x;
    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 0, u, v, c; i < m; i++) cin >> u >> v >> c, ke[u].push_back({v, c}), ke[v].push_back({u, c});

    long long kq = 4e18;
    for (int g : s) {
        vector<long long> d(n + 1, 1e18);
        set<pair<long long, int>> q = {{0, g}};
        d[g] = 0;
        while (!q.empty()) {
            auto [x, u] = *q.begin();
            q.erase(q.begin());
            if (x > d[u]) continue;
            for (auto [v, c] : ke[u]) if (x + c < d[v]) d[v] = x + c, q.insert({d[v], v});
        }
        long long t = 0;
        for (int x : s) t = max(t, d[x]);
        kq = min(kq, t);
    }
    cout << kq << '\n';
}
