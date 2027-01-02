// Trạm cứu hoả - lời giải trâu O(2^N * N^2): thử mọi cách đặt trạm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> h(n), p(n, 0);
    for (auto &x : h) cin >> x;
    for (int i = 1; i < n; i++) cin >> p[i], p[i] += p[i - 1];
    if (n > 20) for (;;) ;

    const long long INF = 4e18;
    vector<vector<long long>> c(n, vector<long long>(n, INF));

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) {
            bool thay = true;
            for (int t = min(i, j) + 1; t < max(i, j); t++) thay &= h[t] < h[i];
            if (thay) c[i][j] = llabs(p[i] - p[j]);
        }

    long long kq = INF;

    for (int m = 0; m < 1 << n; m++) if (__builtin_popcount(m) == k) {
        long long lon = 0;
        for (int j = 0; j < n; j++) {
            long long s = INF;
            for (int i = 0; i < n; i++) if (m >> i & 1) s = min(s, c[i][j]);
            lon = max(lon, s);
        }
        kq = min(kq, lon);
    }

    cout << (kq == INF ? -1 : kq) << '\n';
}
