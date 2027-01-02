// Trâu: thử mọi chỗ bắt đầu của lô cuối, O(k * n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<long long> a(n + 1), f(n + 1, 1e18), g;
    for (int i = 1; i <= n; i++) cin >> a[i];
    f[0] = 0;
    while (k--) {
        g.assign(n + 1, 1e18);
        for (int i = 1; i <= n; i++) {
            long long m = 0;
            for (int j = i; j; j--) m = max(m, a[j]), g[i] = min(g[i], f[j - 1] + m);
        }
        f = g;
    }
    cout << f[n] << '\n';
    return 0;
}
