// Trâu: với mọi cặp (x, y), liệt kê mọi đường đi ngắn nhất và kiểm tra.

#include <bits/stdc++.h>
using namespace std;

int n, m, k;
long long d[105][105];
vector<pair<int, int>> ke[105];
bool can[105];

// Có đường ngắn nhất từ u tới y đi qua đủ số nơi còn thiếu không?
bool tim(int u, int y, int thieu) {
    thieu -= can[u];
    if (u == y) return thieu == 0;
    for (auto [v, w] : ke[u]) if (w + d[v][y] == d[u][y] && tim(v, y, thieu)) return true;
    return false;
}

int main() {
    cin >> n >> m >> k;
    if (n > 100) return 0;
    for (int i = 0; i < k; i++) {
        int u;
        cin >> u;
        can[u] = true;
    }
    for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) d[i][j] = i == j ? 0 : 1e15;
    while (m--) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w}), ke[v].push_back({u, w});
        d[u][v] = d[v][u] = min<long long>(d[u][v], w);
    }
    for (int t = 1; t <= n; t++) for (int i = 1; i <= n; i++) for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][t] + d[t][j]);

    vector<int> kq;
    for (int y = 1; y <= n; y++) {
        bool ok = false;
        for (int x = 1; x <= n && !ok; x++) ok = d[x][y] < 1e15 && tim(x, y, k);
        if (ok) kq.push_back(y);
    }
    cout << kq.size() << '\n';
    for (int y : kq) cout << y << ' ';
    return 0;
}
