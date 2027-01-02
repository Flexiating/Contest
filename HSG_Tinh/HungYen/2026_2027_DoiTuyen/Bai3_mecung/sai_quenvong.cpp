// Sai: ở loại 1 chỉ xét hai người gặp nhau trước khi cả hai đi quá 20 bước; ở loại 4 chỉ đếm tới 20 bước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<vector<int>> f(30, vector<int>(n + 1));
    vector<vector<long long>> s(30, vector<long long>(n + 1));
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> f[0][i];
    for (int i = 1; i <= n; i++) cin >> s[0][i];
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int b = 1; b < 30; b++) for (int i = 1; i <= n; i++) f[b][i] = f[b - 1][f[b - 1][i]], s[b][i] = s[b - 1][i] + s[b - 1][f[b - 1][i]];
    vector<vector<int>> g(n + 1);
    for (int i = 1; i <= n; i++) if (f[0][i] != i) g[f[0][i]].push_back(i);

    while (q--) {
        int t, u, k;
        cin >> t >> u >> k;
        if (t == 1) {
            int b = 0;
            while (u != k && b <= 20) u = f[0][u], k = f[0][k], b++;
            cout << (u == k ? b : -1) << '\n';
        } else if (t == 2) {
            long long x = 0;
            for (int b = 0; b < 30; b++) if (k >> b & 1) x += s[b][u], u = f[b][u];
            cout << u << ' ' << x << '\n';
        } else if (t == 3) {
            int m = 0;
            for (k = min(k, 20); k--; u = f[0][u]) m = max(m, a[u]);
            cout << m << '\n';
        } else if (t == 4) {
            vector<int> h = {u};
            size_t i = 0;
            for (k = min(k, 20); k--;) for (size_t e = h.size(); i < e; i++) for (int v : g[h[i]]) if (v != u && h.size() < 2000) h.push_back(v);
            cout << h.size() << '\n';
        } else a[u] = k;
    }
    return 0;
}
