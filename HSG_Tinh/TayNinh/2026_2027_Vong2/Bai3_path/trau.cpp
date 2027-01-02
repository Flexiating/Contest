// Đường đi ngắn nhất - lời giải trâu: d[a][b] là số bước ít nhất để kết thúc bằng cung
// (a, b), lặp cập nhật tới khi không đổi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    if (n > 400) return 1;

    vector<vector<int>> ke(n + 1, vector<int>(n + 1, 0)), d(n + 1, vector<int>(n + 1, 1e9));
    for (int i = 0, x, y; i < m; i++) cin >> x >> y, ke[x][y] = ke[y][x] = 1;

    set<array<int, 3>> cam;
    for (int i = 0, a, b, c; i < k; i++) cin >> a >> b >> c, cam.insert({a, b, c});

    for (int b = 1; b <= n; b++) if (ke[1][b]) d[1][b] = 1;

    bool doi = true;

    while (doi) {
        doi = false;

        for (int a = 1; a <= n; a++)
            for (int b = 1; b <= n; b++)
                if (d[a][b] < 1e9)
                    for (int c = 1; c <= n; c++)
                        if (ke[b][c] && d[a][b] + 1 < d[b][c] && !cam.count({a, b, c})) d[b][c] = d[a][b] + 1, doi = true;
    }

    int kq = 1e9;
    for (int a = 1; a <= n; a++) kq = min(kq, d[a][n]);

    cout << (kq == 1e9 ? -1 : kq) << '\n';
}
