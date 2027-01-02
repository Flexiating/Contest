// Trâu: mỗi lần đặt máy phát, loang ra các nhà trong bán kính, O(N * Q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n;
    vector<vector<int>> ke(n + 1);
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);
    vector<int> m(n + 1, -1);
    cin >> q;
    while (q--) {
        int t, v, f, d;
        cin >> t >> v;
        if (t == 2) cout << m[v] << '\n';
        else {
            cin >> f >> d;
            vector<array<int, 3>> h = {{v, 0, 0}};
            for (size_t i = 0; i < h.size(); i++) {
                auto [u, c, k] = h[i];
                m[u] = max(m[u], f);
                if (k < d) for (int x : ke[u]) if (x != c) h.push_back({x, u, k + 1});
            }
        }
    }
    return 0;
}
