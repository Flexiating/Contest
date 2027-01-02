// Sai: tham lam, mỗi chuyến lấy món xa nhất rồi lấy thêm món gần nó nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<string> a(n);
    vector<int> o;
    int s = 0;

    for (int i = 0; i < n; i++) {
        cin >> a[i];

        for (int j = 0; j < m; j++) {
            if (a[i][j] == 'X') o.push_back(i * m + j);
            if (a[i][j] == 'S') s = i * m + j;
        }
    }

    o.push_back(s);
    vector<vector<int>> d(k + 1, vector<int>(k + 1));

    for (int g = 0; g <= k; g++) {
        vector<int> xa(n * m, -1);
        queue<int> q;
        q.push(o[g]);
        xa[o[g]] = 0;

        while (!q.empty()) {
            int x = q.front(), i = x / m, j = x % m;
            q.pop();

            for (auto [u, v] : {pair{i + 1, j}, {i - 1, j}, {i, j + 1}, {i, j - 1}}) {
                if (u < 0 || v < 0 || u >= n || v >= m || a[u][v] == '#' || xa[u * m + v] >= 0) continue;
                xa[u * m + v] = xa[x] + 1;
                q.push(u * m + v);
            }
        }

        for (int i = 0; i <= k; i++) d[g][i] = xa[o[i]];
    }

    vector<bool> xong(k, false);
    int tong = 0;

    for (int lan = 0; lan < k; lan++) {
        int x = -1, y = -1;

        for (int i = 0; i < k; i++) {
            if (d[k][i] < 0) { cout << -1; return 0; }
            if (!xong[i] && (x < 0 || d[k][i] > d[k][x])) x = i;
        }

        if (x < 0) break;
        xong[x] = true;

        for (int i = 0; i < k; i++)
            if (!xong[i] && (y < 0 || d[x][i] < d[x][y])) y = i;

        if (y < 0) {
            tong += 2 * d[k][x];
        } else {
            xong[y] = true;
            tong += d[k][x] + d[x][y] + d[y][k];
        }
    }

    cout << tong << endl;

    return 0;
}
