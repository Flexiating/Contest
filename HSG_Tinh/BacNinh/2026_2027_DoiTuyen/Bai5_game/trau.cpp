// Trâu: tìm đường đi trên từng ô của bảng với hai loại bước đúng như đề.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, x, y;
    cin >> n >> k >> x >> y;
    vector<vector<bool>> sang(n + 1, vector<bool>(n + 1));
    while (k--) {
        int r, c;
        cin >> r >> c;
        sang[r][c] = true;
    }

    vector<vector<int>> d(n + 1, vector<int>(n + 1, 1e9));
    vector<bool> hangXong(n + 1), cotXong(n + 1);
    deque<pair<int, int>> q = {{x, y}};
    d[x][y] = 0;

    while (!q.empty()) {
        auto [r, c] = q.front();
        q.pop_front();
        if (!hangXong[r]) {
            hangXong[r] = true;
            for (int j = 1; j <= n; j++) if (sang[r][j] && d[r][j] > d[r][c]) d[r][j] = d[r][c], q.push_front({r, j});
        }
        if (!cotXong[c]) {
            cotXong[c] = true;
            for (int i = 1; i <= n; i++) if (sang[i][c] && d[i][c] > d[r][c]) d[i][c] = d[r][c], q.push_front({i, c});
        }
        for (auto [i, j] : {pair(r + 1, c), pair(r - 1, c), pair(r, c + 1), pair(r, c - 1)}) {
            if (i < 1 || j < 1 || i > n || j > n || sang[i][j] || d[i][j] <= d[r][c] + 1) continue;
            d[i][j] = d[r][c] + 1, q.push_back({i, j});
        }
    }

    cout << min({d[1][1], d[1][n], d[n][1], d[n][n]}) << '\n';
    return 0;
}
