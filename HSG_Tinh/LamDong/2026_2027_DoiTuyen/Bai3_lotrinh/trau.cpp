// Lời giải trâu: thử mọi lộ trình.

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<int> a;
vector<vector<int>> d;
long long tong = 0;

void thu(int u, int k, long long thoiGian) {
    if (k == m) {
        if (u == n) tong = (tong + thoiGian) % 1000000007;
        return;
    }

    for (int v = 1; v <= n; v++)
        if (a[v] == k + 1) thu(v, k + 1, thoiGian + d[u][v]);
}

int main() {
    cin >> n >> m;

    a.resize(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    d.assign(n + 1, vector<int>(n + 1, 1000000));
    for (int i = 1; i <= n; i++) d[i][i] = 0;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        d[u][v] = d[v][u] = 1;
    }

    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);

    thu(1, 1, 0);
    cout << tong << endl;

    return 0;
}
