// Nhảy đảo - lời giải trâu O(N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, d1, d2, kq = 0;
    cin >> n >> d1 >> d2;
    vector<long long> h(n), c(n), a(n), b(n), f(n);
    for (int i = 0; i < n; i++) cin >> h[i] >> c[i] >> a[i] >> b[i];
    for (int i = n - 1; i >= 0; i--) {
        for (long long j = i + a[i]; j <= min(n - 1, i + b[i]); j++) if (d1 <= h[j] - h[i] && h[j] - h[i] <= d2) f[i] = max(f[i], f[j]);
        f[i] += c[i];
        kq = max(kq, f[i]);
    }
    cout << kq << '\n';
}
