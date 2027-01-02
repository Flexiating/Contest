// Xe điện - Dijkstra trên trạng thái (địa điểm, lượng pin), O((n + m) * a * log)
//
// Từ trạng thái (u, p) có hai loại bước:
//   - sạc thêm một đơn vị tại u, tốn t_u phút, tới (u, p + 1);
//   - đi con đường dài w <= p, tốn w phút, tới (v, p - w).
//
// Xe xuất phát từ (1, a). Đáp án là thời gian nhỏ nhất trong các trạng thái ở địa điểm n.

#include <bits/stdc++.h>
using namespace std;

const long long VO_CUNG = 4e18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, a;
    cin >> n >> m >> a;

    vector<int> t(n + 1);
    for (int i = 1; i <= n; i++) cin >> t[i];

    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v, w;
        cin >> u >> v >> w;

        if (w > a) continue;
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
    }

    vector<vector<long long>> d(n + 1, vector<long long>(a + 1, VO_CUNG));
    priority_queue<tuple<long long, int, int>, vector<tuple<long long, int, int>>, greater<>> hang;

    auto capNhat = [&](int u, int pin, long long thoiGian) {
        if (thoiGian < d[u][pin]) {
            d[u][pin] = thoiGian;
            hang.push({thoiGian, u, pin});
        }
    };

    capNhat(1, a, 0);

    while (!hang.empty()) {
        auto [thoiGian, u, pin] = hang.top();
        hang.pop();

        if (thoiGian != d[u][pin]) continue;

        if (u == n) {
            cout << thoiGian << '\n';
            return 0;
        }

        if (t[u] >= 0 && pin < a) capNhat(u, pin + 1, thoiGian + t[u]);

        for (auto [v, w] : ke[u]) {
            if (w <= pin) capNhat(v, pin - w, thoiGian + w);
        }
    }

    cout << -1 << '\n';

    return 0;
}
