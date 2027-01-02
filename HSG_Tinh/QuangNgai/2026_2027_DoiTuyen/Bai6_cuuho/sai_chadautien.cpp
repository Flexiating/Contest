// Sai: lấy cha là thành phố làm giảm khoảng cách cuối cùng trong Dijkstra, không phải số hiệu nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, q;
    cin >> n >> m >> s >> q;
    vector<vector<pair<int, int>>> ke(n + 1);
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w}), ke[v].push_back({u, w});
    }
    vector<long long> d(n + 1, 4e18), h(n + 1);
    vector<int> cha(n + 1);
    set<pair<long long, int>> st = {{d[s] = 0, s}};
    while (!st.empty()) {
        int u = st.begin()->second;
        st.erase(st.begin());
        for (auto [v, w] : ke[u]) if (d[u] + w < d[v]) st.erase({d[v], v}), d[v] = d[u] + w, cha[v] = u, st.insert({d[v], v});
    }
    while (q--) {
        int t, u, x;
        cin >> t >> u >> x;
        if (t == 1) h[u] += x;
        else {
            long long tong = 0;
            while (u != x) {
                if (d[u] < d[x]) swap(u, x);
                tong += h[u], u = cha[u];
            }
            cout << tong + h[u] << '\n';
        }
    }
    return 0;
}
