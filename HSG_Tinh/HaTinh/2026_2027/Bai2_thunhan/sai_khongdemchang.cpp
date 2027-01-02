// Sai: không để ý số chặng đã đi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> x(n), a(n), f(n, -1);
    for (auto &v : x) cin >> v;
    for (auto &v : a) cin >> v;
    f[0] = 0;

    for (int j = 1; j < n; j++) {
        long long l, r;
        cin >> l >> r;
        for (int i = 0; i < j; i++) {
            long long d = x[j] - x[i];
            if (f[i] >= 0 && l <= d && d <= r) f[j] = max(f[j], f[i] + a[j]);
        }
    }

    cout << f[n - 1] << '\n';
    return 0;
}
