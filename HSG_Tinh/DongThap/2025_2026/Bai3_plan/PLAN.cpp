// Kế hoạch xây dựng - O(K * M log N)
//
// Chạy Dijkstra từ từng cửa hàng. Với mỗi giao lộ, nhớ khoảng cách lớn nhất
// tới các cửa hàng. Đáp án là giá trị nhỏ nhất trong các giá trị đó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k, m;
    cin >> n >> k >> m;

    vector<int> cuaHang(k);
    for (int &x : cuaHang) cin >> x;

    vector<vector<pair<int, int>>> ke(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v, c;
        cin >> u >> v >> c;

        ke[u].push_back({v, c});
        ke[v].push_back({u, c});
    }

    const long long VO_CUNG = 1e18;
    vector<long long> xaNhat(n + 1, 0);

    for (int nguon : cuaHang) {
        vector<long long> d(n + 1, VO_CUNG);
        priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;

        d[nguon] = 0;
        hang.push({0, nguon});

        while (!hang.empty()) {
            auto [du, u] = hang.top();
            hang.pop();

            if (du > d[u]) continue;

            for (auto [v, c] : ke[u]) {
                if (du + c < d[v]) {
                    d[v] = du + c;
                    hang.push({d[v], v});
                }
            }
        }

        for (int u = 1; u <= n; u++) xaNhat[u] = max(xaNhat[u], d[u]);
    }

    cout << *min_element(xaNhat.begin() + 1, xaNhat.end()) << '\n';

    return 0;
}
