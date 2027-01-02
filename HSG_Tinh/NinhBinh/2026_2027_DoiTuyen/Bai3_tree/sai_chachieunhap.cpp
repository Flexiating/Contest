// Sai: coi đầu thứ nhất của mỗi cạnh là cha của đầu thứ hai.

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
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1, u, v; i < n; i++) cin >> u >> v, ke[u].push_back(v);
        while (q--) {
            int v;
            cin >> v;
            vector<pair<int, int>> d = {{v, 0}};
            for (size_t i = 0; i < d.size(); i++) {
                auto [u, k] = d[i];
                if (i && k % 2 == 0) a[v] += a[u], a[u] = 0;
                for (int x : ke[u]) d.push_back({x, k + 1});
            }
        }
        for (int i = 1; i <= n; i++) cout << a[i] << ' ';
        cout << '\n';
    }
    return 0;
}
