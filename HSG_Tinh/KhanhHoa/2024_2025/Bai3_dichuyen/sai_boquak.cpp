// Sai: tìm đường ngắn nhất bằng Floyd, bỏ qua giới hạn k tuyến.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<long long>> d(n + 1, vector<long long>(n + 1, 1e18));
    for (int i = 1; i <= n; i++) d[i][i] = 0;

    while (m--) {
        int a, b;
        long long t;
        cin >> a >> b >> t;
        d[a][b] = min(d[a][b], t);
    }

    for (int x = 1; x <= n; x++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][x] + d[x][j]);

    int k, q;
    cin >> k >> q;

    while (q--) {
        int c, e;
        cin >> c >> e;
        cout << (d[c][e] >= 1e18 ? -1 : d[c][e]) << '\n';
    }

    return 0;
}
