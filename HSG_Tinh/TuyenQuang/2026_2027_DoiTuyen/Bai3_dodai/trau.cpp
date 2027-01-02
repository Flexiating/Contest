// Trâu: đi từ mọi đỉnh, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<array<long long, 2>>> ke(n + 1);
    for (int i = 1, u, v, w; i < n; i++) cin >> u >> v >> w, ke[u].push_back({v, w}), ke[v].push_back({u, w});
    long long kq = 0;
    for (int s = 1; s <= n; s++) {
        vector<array<long long, 3>> h = {{s, 0, 0}};
        for (size_t i = 0; i < h.size(); i++) {
            auto [u, c, d] = h[i];
            kq = max(kq, d);
            for (auto [v, w] : ke[u]) if (v != c) h.push_back({v, u, d + w});
        }
    }
    cout << kq << '\n';
    return 0;
}
