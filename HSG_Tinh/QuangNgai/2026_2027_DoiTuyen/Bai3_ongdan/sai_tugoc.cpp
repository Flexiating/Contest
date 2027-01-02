// Sai: chỉ xét các đường đi bắt đầu từ cụm chứa trạm 1.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<long long> p(n + 1), gt(n + 1), xa(n + 1);
    for (int i = 1; i <= n; i++) cin >> p[i];
    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 0, u, v; i < m; i++) cin >> u >> v, ke[u].push_back({v, i}), ke[v].push_back({u, i});
    vector<int> tt(n + 1), low(n + 1), cha(n + 1), oc(n + 1, -1), ct(n + 1), d = {1}, st = {1}, c(n + 1);
    tt[1] = low[1] = 1;
    while (!st.empty()) {
        int u = st.back();
        if (ct[u] == (int)ke[u].size()) {
            st.pop_back(), low[cha[u]] = min(low[cha[u]], low[u]);
            continue;
        }
        auto [v, k] = ke[u][ct[u]++];
        if (k == oc[u]) continue;
        if (tt[v]) low[u] = min(low[u], tt[v]);
        else cha[v] = u, oc[v] = k, d.push_back(v), tt[v] = low[v] = d.size(), st.push_back(v);
    }
    for (int u : d) c[u] = low[u] == tt[u] ? u : c[cha[u]], gt[c[u]] += p[u];
    long long kq = 0;
    for (int u : d) if (c[u] == u) xa[u] = gt[u] + (u == 1 ? 0 : xa[c[cha[u]]]), kq = max(kq, xa[u]);
    cout << kq << '\n';
    return 0;
}
