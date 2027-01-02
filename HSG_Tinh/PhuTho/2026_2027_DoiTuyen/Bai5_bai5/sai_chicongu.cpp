// Sai: chỉ cộng x vào đỉnh u.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> a(n + 1), c(n + 1);
    vector<vector<int>> ke(n + 1);
    vector<int> cha(n + 1), h, st = {1}, vao(n + 1), sz(n + 1, 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);
    while (!st.empty()) {
        int u = st.back();
        st.pop_back(), h.push_back(u), vao[u] = h.size();
        for (int v : ke[u]) if (v != cha[u]) cha[v] = u, st.push_back(v);
    }
    for (int i = n - 1; i; i--) sz[cha[h[i]]] += sz[h[i]];
    auto cong = [&](int i, long long x) { for (; i <= n; i += i & -i) c[i] += x; };
    auto tong = [&](int i) { long long s = 0; for (; i; i -= i & -i) s += c[i]; return s; };
    for (int i = 1; i <= n; i++) cong(vao[i], a[i]);
    while (q--) {
        int t, u, x;
        cin >> t >> u;
        if (t == 1) cin >> x, cong(vao[u], x);
        else cout << tong(vao[u] + sz[u] - 1) - tong(vao[u] - 1) << '\n';
    }
    return 0;
}
