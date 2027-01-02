// Thiết bị bay - lời giải trâu O(N^2 M): f[j][i] là sức chở nhỏ nhất để j
// thiết bị phục vụ xong i nhà đầu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<long long> a(n + 1);
    vector<int> b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    const long long VC = 4e18;
    vector<long long> f(n + 1, VC);

    f[0] = 0;
    for (int i = 1; i <= n && !b[i]; i++) f[i] = 0;

    long long kq = VC;

    for (int j = 1; j <= m; j++) {
        vector<long long> g = f;

        for (int i = 1; i <= n; i++) {
            if (!b[i]) {
                g[i] = min(g[i], g[i - 1]);
                continue;
            }

            long long tong = 0;

            for (int l = i; l >= 1 && b[l]; l--) {
                tong += a[l];
                g[i] = min(g[i], max(f[l - 1], tong));
            }
        }

        f = g;
        kq = min(kq, f[n]);
    }

    bool coNha = count(b.begin() + 1, b.end(), 1) > 0;

    cout << (!coNha || kq == VC ? -1 : kq) << '\n';
}
