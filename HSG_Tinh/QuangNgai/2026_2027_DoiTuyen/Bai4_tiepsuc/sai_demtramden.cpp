// Sai: đón khách của trạm tới thay vì trạm xuất phát.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> t(n + 1), g(n + 1);
    for (int i = 1; i <= n; i++) cin >> t[i];
    for (int i = 1; i <= n; i++) cin >> g[i];
    vector<vector<int>> f(30, t);
    vector<vector<long long>> s(30, vector<long long>(n + 1));
    for (int i = 1; i <= n; i++) s[0][i] = g[t[i]];
    for (int b = 1; b < 30; b++) for (int i = 1; i <= n; i++) f[b][i] = f[b - 1][f[b - 1][i]], s[b][i] = s[b - 1][i] + s[b - 1][f[b - 1][i]];
    while (q--) {
        int u, k;
        long long x = 0;
        cin >> u >> k;
        for (int b = 0; b < 30; b++) if (k >> b & 1) x += s[b][u], u = f[b][u];
        cout << u << ' ' << x << '\n';
    }
    return 0;
}
