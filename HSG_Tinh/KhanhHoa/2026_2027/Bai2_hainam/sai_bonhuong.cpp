// Sai: chỉ đi theo 4 hướng, quên đường chéo.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    vector<vector<long long>> a(m + 2, vector<long long>(n + 2, 0));
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++) cin >> a[i][j];

    long long dapAn = 0;
    int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (!a[i][j]) continue;

            long long tong = 0;
            queue<pair<int, int>> q;
            q.push({i, j});
            tong += a[i][j];
            a[i][j] = 0;

            while (!q.empty()) {
                auto [x, y] = q.front();
                q.pop();

                for (int k = 0; k < 4; k++) {
                    int u = x + dx[k], v = y + dy[k];
                    if (!a[u][v]) continue;

                    tong += a[u][v];
                    a[u][v] = 0;
                    q.push({u, v});
                }
            }

            dapAn = max(dapAn, tong);
        }
    }

    cout << dapAn << endl;

    return 0;
}
