// Trâu: thử mọi chỗ cắt cuối cùng, O(n^2 k).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    vector<long long> f(n + 1, 1e18), g;
    f[0] = 0;
    while (k--) {
        g.assign(n + 1, 1e18);
        for (int j = 1; j <= n; j++) {
            long long x = 0, y = 0;
            for (int i = j; i >= 1; i--) {
                x = max(x, a[i]), y = max(y, b[i]);
                g[j] = min(g[j], f[i - 1] + x + y);
            }
        }
        f = g;
    }

    cout << f[n] << '\n';
    return 0;
}
