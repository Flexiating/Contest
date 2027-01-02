// Trâu: f[u] = mức nguy hiểm nhỏ nhất khi đi đúng i lối đi tới u, O(K * M).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;
    vector<array<int, 3>> e(m);
    for (auto &[u, v, d] : e) cin >> u >> v >> d;
    vector<int> f(n + 1, INT_MAX), g;
    f[1] = 0;
    while (k--) {
        g.assign(n + 1, INT_MAX);
        for (auto [u, v, d] : e) if (f[u] < INT_MAX) g[v] = min(g[v], max(f[u], d));
        f = g;
    }
    int kq = *min_element(f.begin(), f.end());
    cout << (kq == INT_MAX ? -1 : kq) << '\n';
    return 0;
}
