// Sai: nối mỗi thành phố tới trạm gần hơn trên cây, chỉ trừ đi cạnh kề với trạm A.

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
    vector<int> c(n + 1), lon(n + 1);
    iota(c.begin(), c.end(), 0);
    function<int(int)> g = [&](int u) { return c[u] == u ? u : c[u] = g(c[u]); };
    long long s = 0;
    for (auto [w, u, v] : e) if (g(u) != g(v)) c[g(u)] = g(v), s += w, lon[u] = w, lon[v] = w;
    cin >> q;
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << s - max(lon[a], lon[b]) << '\n';
    }
    return 0;
}
