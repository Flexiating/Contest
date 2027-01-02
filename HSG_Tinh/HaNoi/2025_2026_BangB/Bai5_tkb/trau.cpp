// Tìm kho báu - lời giải trâu: lặp cập nhật (Bellman-Ford) tới khi không đổi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<string> a(m);
    for (auto &x : a) cin >> x;

    const int VC = 1e9;
    vector<vector<int>> d(m, vector<int>(n, VC));
    int ki = 0, kj = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j] == '@') d[i][j] = 0;
            if (a[i][j] == '#') ki = i, kj = j;
        }
    }

    const int di[] = {1, -1, 0, 0}, dj[] = {0, 0, 1, -1};
    bool doi = true;

    while (doi) {
        doi = false;

        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (d[i][j] == VC) continue;

                for (int h = 0; h < 4; h++) {
                    int x = i + di[h], y = j + dj[h], qua = 0;

                    while (x >= 0 && x < m && y >= 0 && y < n && a[x][y] == '1') {
                        x += di[h];
                        y += dj[h];
                        qua = 1;
                    }

                    if (x < 0 || x >= m || y < 0 || y >= n) continue;

                    if (d[i][j] + qua < d[x][y]) {
                        d[x][y] = d[i][j] + qua;
                        doi = true;
                    }
                }
            }
        }
    }

    cout << d[ki][kj] << '\n';

    return 0;
}
