// Khu vườn - lời giải trâu O(N * (tổng đất)): f[d] là chi phí ít nhất khi có d đơn vị
// đang được chuyển từ trái sang phải (d âm là chuyển ngược lại).

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, x, y, z;
    cin >> n >> x >> y >> z;
    vector<int> a(n), b(n);
    int s = 0;
    for (int i = 0; i < n; i++) cin >> a[i] >> b[i], s += max(a[i], b[i]);

    const long long INF = 4e18;
    vector<long long> f(2 * s + 1, INF);
    f[s] = 0;

    for (int i = 0; i < n; i++) {
        vector<long long> g(2 * s + 1, INF);
        for (int d = 0; d <= 2 * s; d++) {
            int e = d + a[i] - b[i];
            if (f[d] < INF && e >= 0 && e <= 2 * s) g[e] = f[d];
        }
        for (int d = 1; d <= 2 * s; d++) if (g[d - 1] < INF) g[d] = min(g[d], g[d - 1] + x);
        for (int d = 2 * s - 1; d >= 0; d--) if (g[d + 1] < INF) g[d] = min(g[d], g[d + 1] + y);
        if (i + 1 < n) for (int d = 0; d <= 2 * s; d++) if (g[d] < INF) g[d] += z * abs(d - s);
        f = g;
    }

    cout << f[s] << '\n';
}
