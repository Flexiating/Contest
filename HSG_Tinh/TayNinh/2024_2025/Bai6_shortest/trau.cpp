// Lời giải trâu: Floyd trên từng loại đường, O(N^3).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m[2];
    scanf("%d %d %d", &n, &m[0], &m[1]);

    if (n > 1000) return 1;

    const int VO_CUNG = 1e9;
    vector<vector<int>> d[2];

    for (int t = 0; t < 2; t++) {
        d[t].assign(n + 1, vector<int>(n + 1, VO_CUNG));
        for (int i = 1; i <= n; i++) d[t][i][i] = 0;

        while (m[t]--) {
            int a, b, w;
            scanf("%d %d %d", &a, &b, &w);
            d[t][a][b] = min(d[t][a][b], w);
        }

        for (int k = 1; k <= n; k++) {
            for (int i = 1; i <= n; i++) {
                for (int j = 1; j <= n; j++) d[t][i][j] = min(d[t][i][j], d[t][i][k] + d[t][k][j]);
            }
        }
    }

    int u, v, kq = VO_CUNG;
    scanf("%d %d", &u, &v);

    for (int z = 1; z <= n; z++) {
        if (z == u || z == v) continue;
        kq = min({kq, d[0][u][z] + d[1][z][v], d[1][u][z] + d[0][z][v]});
    }

    printf("%d\n", kq);

    return 0;
}
