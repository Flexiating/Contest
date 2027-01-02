// SAI: bỏ qua công sai y.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n + 2), b(n + 2), t(q + 1);
    vector<vector<pair<int, long long>>> e(n + 2);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];
    for (int k = 1; k <= q; k++) { long long l, r, x, y; cin >> l >> r >> x >> y; e[l].push_back({k, x}), e[r + 1].push_back({k, -x}); }
    for (int i = 1; i <= n; i++) {
        for (auto [k, x] : e[i]) for (int j = k; j <= q; j += j & -j) t[j] += x;
        long long c = b[i] - a[i];
        int p = 0;
        for (int s = 1 << 17; s; s /= 2) if (p + s <= q && t[p + s] < c) c -= t[p += s];
        cout << (p == q ? -1 : p + 1) << ' ';
    }
    cout << '\n';
}
