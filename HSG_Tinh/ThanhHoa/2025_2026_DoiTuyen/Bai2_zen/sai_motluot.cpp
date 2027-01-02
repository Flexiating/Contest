// Sai: chỉ lấp khung bao của mỗi thành phần ban đầu một lần, không xét các thành phần dính vào nhau
// sau khi lấp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<string> a(n);
    for (auto &x : a) cin >> x;

    vector<string> b = a;
    vector<vector<int>> cong(n + 1, vector<int>(m + 1, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (a[i][j] == '#') continue;

            int x1 = i, x2 = i, y1 = j, y2 = j;
            vector<pair<int, int>> q = {{i, j}};
            a[i][j] = '#';

            for (size_t t = 0; t < q.size(); t++) {
                auto [x, y] = q[t];
                x1 = min(x1, x);
                x2 = max(x2, x);
                y1 = min(y1, y);
                y2 = max(y2, y);

                const int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};

                for (int h = 0; h < 4; h++) {
                    int u = x + dx[h], v = y + dy[h];
                    if (u < 0 || v < 0 || u >= n || v >= m || a[u][v] == '#') continue;

                    a[u][v] = '#';
                    q.push_back({u, v});
                }
            }

            cong[x1][y1]++;
            cong[x2 + 1][y1]--;
            cong[x1][y2 + 1]--;
            cong[x2 + 1][y2 + 1]++;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            if (i) cong[i][j] += cong[i - 1][j];
            if (j) cong[i][j] += cong[i][j - 1];
            if (i && j) cong[i][j] -= cong[i - 1][j - 1];
            if (cong[i][j] > 0) b[i][j] = '.';
        }

        cout << b[i] << '\n';
    }

    return 0;
}
