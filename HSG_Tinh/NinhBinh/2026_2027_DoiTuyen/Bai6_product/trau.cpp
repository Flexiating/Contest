// Trâu: đi từ mỗi đỉnh tới mọi đỉnh khác, O(N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<vector<array<int, 2>>> ke(n + 1);
    for (int i = 1, u, v, w; i < n; i++) cin >> u >> v >> w, ke[u].push_back({v, w % m}), ke[v].push_back({u, w % m});
    long long kq = 0;
    for (int s = 1; s <= n; s++) {
        vector<array<int, 3>> h = {{s, 0, 1 % m}};
        for (size_t i = 0; i < h.size(); i++) {
            auto [u, c, t] = h[i];
            kq += u > s && t == 0;
            for (auto [v, w] : ke[u]) if (v != c) h.push_back({v, u, t * w % m});
        }
    }
    cout << kq << '\n';
    return 0;
}
