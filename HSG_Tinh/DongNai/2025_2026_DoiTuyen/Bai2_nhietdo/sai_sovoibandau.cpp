// SAI: so nhiệt độ với phòng ban đầu thay vì với phòng kề vừa rời đi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n, t;
    scanf("%d %d %d", &m, &n, &t);

    vector<vector<int>> a(m, vector<int>(n)), dau = a;
    for (auto &d : a) for (int &x : d) scanf("%d", &x);
    for (auto &d : dau) for (int &x : d) scanf("%d", &x);

    long long tong = 0;

    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) {
        if (!dau[i][j]) continue;

        set<array<int, 3>> h = {{0, i, j}};
        vector<vector<char>> xong(m, vector<char>(n, 0));
        int dem = 0, nguong = 0;

        while (!h.empty() && dem < t) {
            auto [d, x, y] = *h.begin();
            h.erase(h.begin());
            if (xong[x][y]) continue;
            xong[x][y] = 1, dem++, nguong = max(nguong, d);

            for (auto [u, v] : {pair{x + 1, y}, {x - 1, y}, {x, y + 1}, {x, y - 1}}) {
                if (u >= 0 && u < m && v >= 0 && v < n && !xong[u][v]) h.insert({abs(a[u][v] - a[i][j]), u, v});
            }
        }
        tong += nguong;
    }

    printf("%lld\n", tong);

    return 0;
}
