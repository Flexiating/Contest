// Sai: chỉ dựng bảng nhảy tới 2^17, không đủ cho k lớn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<vector<int>> f(18, vector<int>(n + 1));
    vector<vector<long long>> s(18, vector<long long>(n + 1));
    for (int i = 1; i <= n; i++) cin >> f[0][i];
    for (int i = 1; i <= n; i++) cin >> s[0][i];
    for (int b = 1; b < 18; b++) for (int i = 1; i <= n; i++) f[b][i] = f[b - 1][f[b - 1][i]], s[b][i] = s[b - 1][i] + s[b - 1][f[b - 1][i]];
    while (q--) {
        int u, k;
        long long x = 0;
        cin >> u >> k;
        for (int b = 0; b < 18; b++) if (k >> b & 1) x += s[b][u], u = f[b][u];
        cout << u << ' ' << x << '\n';
    }
    return 0;
}
