// Sai: chỉ đếm các đường đi giữa một đỉnh và tổ tiên của nó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<array<int, 2>>> ke(n + 1);
    for (int i = 1, u, v, w; i < n; i++) cin >> u >> v >> w, w = __gcd(w, m), ke[u].push_back({v, w}), ke[v].push_back({u, w});
    vector<int> h = {1}, cha(n + 1), cc(n + 1);
    for (size_t i = 0; i < h.size(); i++) for (auto [v, w] : ke[h[i]]) if (v != cha[h[i]]) cha[v] = h[i], cc[v] = w, h.push_back(v);
    vector<map<int, long long>> f(n + 1);
    long long kq = 0;
    for (int i = n - 1; i >= 0; i--) {
        int v = h[i];
        kq += f[v].count(m) ? f[v][m] : 0;
        f[v][1]++;
        for (auto [d, s] : f[v]) f[cha[v]][__gcd(d * cc[v], m)] += s;
    }
    cout << kq << '\n';
    return 0;
}
