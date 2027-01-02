// Xây dựng dãy đẹp - lời giải trâu O(2^M * M * N).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> m;
    vector<pair<int, int>> t(m);
    for (auto &[l, r] : t) cin >> l >> r;
    if (m > 25) for (;;) ;

    int kq = m;

    for (int s = 0; s < 1 << m; s++) {
        int bo = m - __builtin_popcount(s);
        if (bo >= kq) continue;

        vector<int> b(n + 2, 0);
        for (int i = 0; i < m; i++) if (s >> i & 1) b[t[i].first]++, b[t[i].second + 1]--;
        bool ok = true;
        for (int i = 1; i <= n; i++) b[i] += b[i - 1], ok &= b[i] <= a[i];
        if (ok) kq = bo;
    }

    cout << kq << '\n';
}
