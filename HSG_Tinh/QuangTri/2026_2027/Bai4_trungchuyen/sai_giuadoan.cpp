// Sai: luôn đặt trạm ở chính giữa nhóm.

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

    auto c = [&](int l, int r) {
        long long p = (l + r) / 2;
        return p * (A[p] - A[l - 1]) - (B[p] - B[l - 1]) + (B[r] - B[p]) - p * (A[r] - A[p]);
    };

    vector<long long> f(n + 1, 1e18), g;
    f[0] = 0;
    while (k--) {
        g.assign(n + 1, 1e18);
        for (int i = 1; i <= n; i++) for (int j = 0; j < i; j++) g[i] = min(g[i], f[j] + c(j + 1, i));
        f = g;
    }

    cout << f[n] << '\n';
    return 0;
}
