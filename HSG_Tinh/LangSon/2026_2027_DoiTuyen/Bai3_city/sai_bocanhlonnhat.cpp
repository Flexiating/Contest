// Sai: luôn bỏ cạnh lớn nhất của cả cây khung.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m;
    vector<array<int, 3>> e(m);
    for (auto &[w, u, v] : e) cin >> u >> v >> w;
    sort(e.begin(), e.end());
    vector<int> c(n + 1);
    iota(c.begin(), c.end(), 0);
    function<int(int)> g = [&](int u) { return c[u] == u ? u : c[u] = g(c[u]); };
    long long s = 0, x = 0;
    for (auto [w, u, v] : e) if (g(u) != g(v)) c[g(u)] = g(v), s += w, x = w;
    cin >> q;
    while (q--) cout << s - x << '\n';
    return 0;
}
