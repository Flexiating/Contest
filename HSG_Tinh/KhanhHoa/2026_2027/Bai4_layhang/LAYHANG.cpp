// Robot lấy hàng - loang và quy hoạch động trên tập con, O(K * N * M + 2^K * K)
//
// Loang từ S và từ mỗi món hàng để có khoảng cách ngắn nhất giữa chúng. Một chuyến lấy món i và
// món j tốn d(S, i) + d(i, j) + d(j, S); chuyến chỉ lấy món i tốn 2 * d(S, i).
//
// f[tap] là thời gian ít nhất để lấy hết các món trong tap. Thứ tự các chuyến không quan trọng,
// nên luôn cho chuyến tiếp theo lấy món có số hiệu nhỏ nhất chưa lấy.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, k;
    cin >> n >> m >> k;

    vector<string> a(n);
    vector<pair<int, int>> hang;    // vị trí các món hàng, cuối cùng là S
    pair<int, int> s;

    for (int i = 0; i < n; i++) {
        cin >> a[i];

        for (int j = 0; j < m; j++) {
            if (a[i][j] == 'X') hang.push_back({i, j});
            if (a[i][j] == 'S') s = {i, j};
        }
    }

    hang.push_back(s);

    vector<vector<int>> d(k + 1, vector<int>(k + 1));
    int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};

    for (int goc = 0; goc <= k; goc++) {
        vector<vector<int>> xa(n, vector<int>(m, -1));
        queue<pair<int, int>> q;

        xa[hang[goc].first][hang[goc].second] = 0;
        q.push(hang[goc]);

        while (!q.empty()) {
            auto [x, y] = q.front();
            q.pop();

            for (int h = 0; h < 4; h++) {
                int u = x + dx[h], v = y + dy[h];

                if (u < 0 || v < 0 || u >= n || v >= m) continue;
                if (a[u][v] == '#' || xa[u][v] != -1) continue;

                xa[u][v] = xa[x][y] + 1;
                q.push({u, v});
            }
        }

        for (int i = 0; i <= k; i++) d[goc][i] = xa[hang[i].first][hang[i].second];
    }

    for (int i = 0; i < k; i++) {
        if (d[k][i] == -1) {
            cout << -1 << endl;
            return 0;
        }
    }

    vector<int> f(1 << k, INT_MAX);
    f[0] = 0;

    for (int tap = 0; tap + 1 < (1 << k); tap++) {
        if (f[tap] == INT_MAX) continue;

        int i = 0;
        while (tap >> i & 1) i++;

        for (int j = i; j < k; j++) {
            if (tap >> j & 1) continue;

            int moi = tap | 1 << i | 1 << j;
            f[moi] = min(f[moi], f[tap] + d[k][i] + d[i][j] + d[j][k]);
        }
    }

    cout << f[(1 << k) - 1] << endl;

    return 0;
}
