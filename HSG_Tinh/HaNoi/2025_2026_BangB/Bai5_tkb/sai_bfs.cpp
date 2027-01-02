// SAI: BFS thường, coi mỗi bước đi bộ cũng tốn 1 rồi đếm số lần nhảy trên đường đó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<string> a(m);
    for (auto &x : a) cin >> x;

    vector<vector<int>> d(m, vector<int>(n, -1)), nh(m, vector<int>(n, 0));
    queue<pair<int, int>> q;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j] == '@') {
                d[i][j] = 0;
                q.push({i, j});
            }
        }
    }

    const int di[] = {1, -1, 0, 0}, dj[] = {0, 0, 1, -1};

    while (!q.empty()) {
        auto [i, j] = q.front();
        q.pop();

        if (a[i][j] == '#') {
            cout << nh[i][j] << '\n';
            return 0;
        }

        for (int h = 0; h < 4; h++) {
            int x = i + di[h], y = j + dj[h], qua = 0;

            while (x >= 0 && x < m && y >= 0 && y < n && a[x][y] == '1') x += di[h], y += dj[h], qua = 1;

            if (x < 0 || x >= m || y < 0 || y >= n || d[x][y] != -1) continue;

            d[x][y] = d[i][j] + 1;
            nh[x][y] = nh[i][j] + qua;
            q.push({x, y});
        }
    }
}
