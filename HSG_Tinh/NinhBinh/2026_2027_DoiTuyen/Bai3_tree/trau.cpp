// Trâu: duyệt cả cây con cho mỗi thao tác, O(N * Q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n, q;
        cin >> n >> q;
        vector<long long> a(n + 1);
        vector<vector<int>> ke(n + 1);
        vector<int> cha(n + 1), h = {1};
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1, u, v; i < n; i++) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);
        for (size_t i = 0; i < h.size(); i++) for (int v : ke[h[i]]) if (v != cha[h[i]]) cha[v] = h[i], h.push_back(v);
        while (q--) {
            int v;
            cin >> v;
            vector<pair<int, int>> d = {{v, 0}};
            for (size_t i = 0; i < d.size(); i++) {
                auto [u, k] = d[i];
                if (i && k % 2 == 0) a[v] += a[u], a[u] = 0;
                for (int x : ke[u]) if (x != cha[u]) d.push_back({x, k + 1});
            }
        }
        for (int i = 1; i <= n; i++) cout << a[i] << ' ';
        cout << '\n';
    }
    return 0;
}
