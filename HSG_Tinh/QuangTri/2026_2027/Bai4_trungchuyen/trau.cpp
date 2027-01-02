// Trâu: thử mọi chỗ cắt và mọi chỗ đặt trạm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<vector<long long>> c(n + 2, vector<long long>(n + 2, 4e18));
    for (int l = 1; l <= n; l++) {
        for (int p = l; p <= n; p++) {
            long long x = 0;
            for (int i = l; i < p; i++) x += a[i] * (p - i);
            for (int r = p; r <= n; r++) x += a[r] * (r - p), c[l][r] = min(c[l][r], x);
        }
    }

    vector<vector<long long>> f(k + 1, vector<long long>(n + 1, 1e18));
    f[0][0] = 0;
    for (int g = 1; g <= k; g++) {
        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) f[g][i] = min(f[g][i], f[g - 1][j] + c[j + 1][i]);
        }
    }

    cout << f[k][n] << '\n';
    return 0;
}
