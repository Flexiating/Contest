// Trâu: tìm từng thành phần cát, nếu chưa là hình chữ nhật thì lấp đầy khung bao của nó, rồi
// làm lại từ đầu cho tới khi không còn gì đổi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<string> a(n);
    for (auto &x : a) cin >> x;

    bool doi = true;

    while (doi) {
        doi = false;
        vector<vector<bool>> tham(n, vector<bool>(m, false));

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (a[i][j] == '#' || tham[i][j]) continue;

                int x1 = i, x2 = i, y1 = j, y2 = j;
                vector<pair<int, int>> q = {{i, j}};
                tham[i][j] = true;

                for (size_t t = 0; t < q.size(); t++) {
                    auto [x, y] = q[t];
                    x1 = min(x1, x);
                    x2 = max(x2, x);
                    y1 = min(y1, y);
                    y2 = max(y2, y);

                    const int dx[] = {0, 0, 1, -1}, dy[] = {1, -1, 0, 0};

                    for (int h = 0; h < 4; h++) {
                        int u = x + dx[h], v = y + dy[h];
                        if (u < 0 || v < 0 || u >= n || v >= m || a[u][v] == '#' || tham[u][v]) continue;

                        tham[u][v] = true;
                        q.push_back({u, v});
                    }
                }

                for (int x = x1; x <= x2; x++) {
                    for (int y = y1; y <= y2; y++) {
                        if (a[x][y] == '#') {
                            a[x][y] = '.';
                            tham[x][y] = true;
                            doi = true;
                        }
                    }
                }
            }
        }
    }

    for (auto &x : a) cout << x << '\n';

    return 0;
}
