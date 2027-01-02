// Chậm: tính chi phí nhanh nhưng vẫn thử mọi chỗ cắt, O(N^2 K).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> A(n + 1), B(n + 1);
    for (int i = 1; i <= n; i++) {
        long long a;
        cin >> a;
        A[i] = A[i - 1] + a, B[i] = B[i - 1] + a * i;
    }

    vector<vector<long long>> c(n + 2, vector<long long>(n + 2));
    for (int l = 1; l <= n; l++) {
        long long p = l;
        for (int r = l; r <= n; r++) {
            while (2 * (A[p] - A[l - 1]) < A[r] - A[l - 1]) p++;
            c[r][l] = p * (A[p] - A[l - 1]) - (B[p] - B[l - 1]) + (B[r] - B[p]) - p * (A[r] - A[p]);
        }
    }

    vector<long long> f(n + 1, 1e18), g;
    f[0] = 0;
    while (k--) {
        g.assign(n + 1, 1e18);
        for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) g[i] = min(g[i], f[j] + c[i][j + 1]);
        f = g;
    }

    cout << f[n] << '\n';
    return 0;
}
