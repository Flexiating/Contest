// SAI: cho robot dừng ở ô bất kì trên đường trượt.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<string> k(m);
    for (string &s : k) cin >> s;

    int x1 = m, y1 = n, x2 = -1, y2 = -1;
    vector<vector<int>> t(m + 1, vector<int>(n + 1, 0));
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
        if (k[i][j] == 'R') x1 = min(x1, i), y1 = min(y1, j), x2 = max(x2, i), y2 = max(y2, j);
        t[i + 1][j + 1] = t[i][j + 1] + t[i + 1][j] - t[i][j] + (k[i][j] == '#');
    }

    int a = x2 - x1 + 1, b = y2 - y1 + 1;
    vector<vector<int>> d(m, vector<int>(n, -1));
    queue<pair<int, int>> h;
    d[x1][y1] = 0;
    h.push({x1, y1});

    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};
    while (!h.empty()) {
        auto [x, y] = h.front();
        h.pop();

        for (int w = 0; w < 4; w++) {
            int u = x, v = y;
            while (true) {
                u += dx[w], v += dy[w];
                if (u < 0 || v < 0 || u + a > m || v + b > n) {
                    cout << d[x][y] + 1 << endl;
                    return 0;
                }
                if (t[u + a][v + b] - t[u][v + b] - t[u + a][v] + t[u][v]) break;
                if (d[u][v] == -1) d[u][v] = d[x][y] + 1, h.push({u, v});
            }
        }
    }

    cout << -1 << endl;

    return 0;
}
