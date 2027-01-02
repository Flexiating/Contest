// Trung tâm dữ liệu - lời giải trâu O(2^N * N): thử mọi tập trạm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    if (n > 20) return 1;

    vector<vector<int>> d(n, vector<int>(n, 99));
    for (int i = 0; i < n; i++) d[i][i] = 0;

    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        d[u - 1][v - 1] = d[v - 1][u - 1] = 1;
    }

    for (int k = 0; k < n; k++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) d[i][j] = min(d[i][j], d[i][k] + d[k][j]);

    vector<int> kq(n + 1, 0);

    for (int s = 1; s < (1 << n); s++) {
        int nho = INT_MAX, dem = 0;

        for (int h = 0; h < n; h++) {
            int tong = 0;
            for (int i = 0; i < n; i++) if (s >> i & 1) tong += d[h][i];

            if (tong < nho) nho = tong, dem = 0;
            dem += tong == nho;
        }

        int j = __builtin_popcount(s);
        kq[j] = max(kq[j], dem);
    }

    for (int j = 1; j <= n; j++) cout << kq[j] << '\n';
}
