// Sai: tìm đường dùng đúng k tuyến thay cho không quá k tuyến.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    typedef vector<vector<long long>> Bang;
    const long long VC = 1e18;
    Bang t(n + 1, vector<long long>(n + 1, VC)), d = t;
    for (int i = 1; i <= n; i++) d[i][i] = 0;

    while (m--) {
        int a, b;
        long long x;
        cin >> a >> b >> x;
        t[a][b] = min(t[a][b], x);
    }

    auto nhan = [&](const Bang &a, const Bang &b) {
        Bang c(n + 1, vector<long long>(n + 1, VC));

        for (int i = 1; i <= n; i++)
            for (int x = 1; x <= n; x++)
                for (int j = 1; j <= n; j++) c[i][j] = min(c[i][j], a[i][x] + b[x][j]);

        return c;
    };

    int k, q;
    cin >> k >> q;

    for (; k > 0; k /= 2) {
        if (k % 2) d = nhan(d, t);
        t = nhan(t, t);
    }

    while (q--) {
        int c, e;
        cin >> c >> e;
        cout << (d[c][e] >= VC ? -1 : d[c][e]) << '\n';
    }

    return 0;
}
