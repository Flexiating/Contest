// Sai: coi các ghế tô sẵn đã được cho theo thứ tự tăng dần.

#include <bits/stdc++.h>
using namespace std;

const long long P = 1e9 + 7;

long long mu(long long a, long long b) {
    long long r = 1;
    for (a %= P; b > 0; b /= 2, a = a * a % P) if (b & 1) r = r * a % P;
    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        long long n, k, m;
        cin >> n >> k >> m;
        vector<array<long long, 2>> g(m);
        for (auto &[p, c] : g) cin >> p >> c;
        long long ng = mu(k, P - 2), kq = 1;
        if (!m) kq = (mu(k - 1, n) + (n % 2 ? P - 1 : 1) * (k - 1)) % P;
        for (int i = 0; i < m; i++) {
            auto a = g[i], b = g[(i + 1) % m];
            long long d = b[0] - a[0];
            if (d <= 0) d += n;
            long long e = d % 2 ? P - 1 : 1, x = mu(k - 1, d);
            x += a[1] == b[1] ? e * (k - 1) % P : P - e;
            kq = kq * (x % P) % P * ng % P;
        }
        cout << kq << '\n';
    }
    return 0;
}
