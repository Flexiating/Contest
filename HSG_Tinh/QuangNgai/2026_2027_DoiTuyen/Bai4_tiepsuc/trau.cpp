// Trâu: đi từng chuyến.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> t(n + 1), g(n + 1);
    for (int i = 1; i <= n; i++) cin >> t[i];
    for (int i = 1; i <= n; i++) cin >> g[i];
    while (q--) {
        long long u, k, s = 0;
        cin >> u >> k;
        while (k--) s += g[u], u = t[u];
        cout << u << ' ' << s << '\n';
    }
    return 0;
}
