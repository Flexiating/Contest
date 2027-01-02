// Hái nấm - loang theo 8 hướng, O(M * N)
//
// Các ô có nấm kề nhau (kể cả chéo) tạo thành các vùng. Từ một ô luôn đi được hết cả vùng, nên
// kết quả là tổng lớn nhất của một vùng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    vector<vector<long long>> a(m, vector<long long>(n));
    for (auto &hang : a)
        for (long long &x : hang) cin >> x;

    long long dapAn = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (a[i][j] == 0) continue;

            long long tong = a[i][j];
            a[i][j] = 0;    // đánh dấu đã hái

            queue<pair<int, int>> hang;
            hang.push({i, j});

            while (!hang.empty()) {
                auto [x, y] = hang.front();
                hang.pop();

                for (int u = max(0, x - 1); u <= min(m - 1, x + 1); u++) {
                    for (int v = max(0, y - 1); v <= min(n - 1, y + 1); v++) {
                        if (a[u][v] == 0) continue;

                        tong += a[u][v];
                        a[u][v] = 0;
                        hang.push({u, v});
                    }
                }
            }

            dapAn = max(dapAn, tong);
        }
    }

    cout << dapAn << endl;

    return 0;
}
