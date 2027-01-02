// Trâu: thử mọi chỗ cắt cuối, O(k * n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<long long> f(n + 1, 1e18), g;
    f[0] = 0;
    while (k--) {
        g.assign(n + 1, 1e18);
        for (int i = 1; i <= n; i++) {
            vector<int> c(n + 1);
            long long x = 0;
            for (int j = i; j >= 1; j--) x += c[a[j]]++, g[i] = min(g[i], f[j - 1] + x);
        }
        f = g;
    }
    cout << f[n] << '\n';
    return 0;
}
