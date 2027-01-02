// Kế hoạch xây dựng - lời giải trâu O(K * N * M): Bellman-Ford từ mỗi cửa hàng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, m;
    cin >> n >> k >> m;

    vector<int> s(k);
    for (int &x : s) cin >> x;

    vector<array<int, 3>> e(m);
    for (auto &[u, v, c] : e) cin >> u >> v >> c;

    vector<long long> xa(n + 1, 0);

    for (int nguon : s) {
        vector<long long> d(n + 1, 1e18);
        d[nguon] = 0;

        for (int lan = 1; lan < n; lan++) {
            for (auto [u, v, c] : e) {
                d[v] = min(d[v], d[u] + c);
                d[u] = min(d[u], d[v] + c);
            }
        }

        for (int u = 1; u <= n; u++) xa[u] = max(xa[u], d[u]);
    }

    cout << *min_element(xa.begin() + 1, xa.end()) << '\n';
}
