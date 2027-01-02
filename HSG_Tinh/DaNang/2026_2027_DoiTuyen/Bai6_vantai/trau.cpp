// Lời giải trâu: tính chi phí giữa mọi cặp xã, O(n^3).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    const int VO_CUNG = 2e9;

    if (n > 3000) n = 3000;    // không đủ bộ nhớ cho test lớn, chấp nhận sai
    vector<vector<int>> d(n + 1, vector<int>(n + 1, VO_CUNG));

    while (m--) {
        int x, y, w;
        cin >> x >> y >> w;

        if (x <= n && y <= n) d[x][y] = d[y][x] = min(d[x][y], w);
    }

    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], max(d[i][k], d[k][j]));

    for (int i = 1; i <= n; i++) {
        long long tong = 0;

        for (int j = 1; j <= n; j++)
            if (i != j) tong += d[i][j];

        cout << tong << " \n"[i == n];
    }

    return 0;
}
