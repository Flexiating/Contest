// Trâu: đi từng bước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> f(n + 1), w(n + 1), a(n + 1);
    for (int i = 1; i <= n; i++) cin >> f[i];
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 1; i <= n; i++) cin >> a[i];

    while (q--) {
        long long t, u, k;
        cin >> t >> u >> k;
        if (t == 1) {
            int b = 0;
            while (u != k && b <= 2 * n) u = f[u], k = f[k], b++;
            cout << (u == k ? b : -1) << '\n';
        } else if (t == 2) {
            long long s = 0;
            while (k--) s += w[u], u = f[u];
            cout << u << ' ' << s << '\n';
        } else if (t == 3) {
            long long m = 0;
            for (k = min<long long>(k, n); k--; u = f[u]) m = max(m, a[u]);
            cout << m << '\n';
        } else if (t == 4) {
            int dem = 0;
            for (int x = 1; x <= n; x++) {
                int y = x;
                long long b = min<long long>(k, n);
                while (y != u && b) y = f[y], b--;
                dem += y == u;
            }
            cout << dem << '\n';
        } else a[u] = k;
    }
    return 0;
}
