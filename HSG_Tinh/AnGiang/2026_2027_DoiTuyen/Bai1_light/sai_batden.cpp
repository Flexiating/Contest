// SAI: coi thao tác là bật đèn, không phải đảo.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n, q, s = 0;
    cin >> m >> n >> q;
    vector<vector<int>> a(m + 2, vector<int>(n + 2, 0));
    while (q--) { int x, y, u, v; cin >> x >> y >> u >> v; a[x][y]++, a[x][v + 1]--, a[u + 1][y]--, a[u + 1][v + 1]++; }
    for (int i = 1; i <= m; i++) for (int j = 1; j <= n; j++) a[i][j] += a[i - 1][j] + a[i][j - 1] - a[i - 1][j - 1], s += a[i][j] > 0;
    cout << s << '\n';
}
