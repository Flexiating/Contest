// Lời giải trâu: với mỗi phòng đánh dấu, tìm nhị phân ngưỡng rồi loang để đếm phòng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n, t;
    scanf("%d %d %d", &m, &n, &t);

    vector<vector<int>> a(m, vector<int>(n)), dau = a;
    for (auto &d : a) for (int &x : d) scanf("%d", &x);
    for (auto &d : dau) for (int &x : d) scanf("%d", &x);

    auto demPhong = [&](int x, int y, int nguong) {
        vector<vector<char>> toi(m, vector<char>(n, 0));
        vector<pair<int, int>> h = {{x, y}};
        toi[x][y] = 1;

        for (size_t i = 0; i < h.size(); i++) {
            auto [p, q] = h[i];
            for (auto [u, v] : {pair{p + 1, q}, {p - 1, q}, {p, q + 1}, {p, q - 1}}) {
                if (u < 0 || u >= m || v < 0 || v >= n || toi[u][v]) continue;
                if (abs(a[u][v] - a[p][q]) <= nguong) toi[u][v] = 1, h.push_back({u, v});
            }
        }

        return (int)h.size();
    };

    long long tong = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (!dau[i][j]) continue;

            int thap = -1, cao = 1'000'000'000;
            while (cao - thap > 1) {
                int giua = (thap + cao) / 2;
                if (demPhong(i, j, giua) >= t) cao = giua;
                else thap = giua;
            }

            tong += cao;
        }
    }

    printf("%lld\n", tong);

    return 0;
}
