// Sai: tìm đường đi có nhiều cạnh nhất rồi mới tính độ dài của nó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<vector<array<long long, 2>>> ke(n + 1);
    for (int i = 1, u, v, w; i < n; i++) cin >> u >> v >> w, ke[u].push_back({v, w}), ke[v].push_back({u, w});
    auto di = [&](long long s) {
        vector<array<long long, 4>> h = {{s, 0, 0, 0}};
        array<long long, 4> t = h[0];
        for (size_t i = 0; i < h.size(); i++) {
            auto [u, c, d, k] = h[i];
            if (k > t[3] || (k == t[3] && d > t[2])) t = h[i];
            for (auto [v, w] : ke[u]) if (v != c) h.push_back({v, u, d + w, k + 1});
        }
        return t;
    };
    cout << di(di(1)[0])[2] << '\n';
    return 0;
}
