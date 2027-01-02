// Sai: coi dãy ghế là một hàng thẳng, quên ghế n kề ghế 1.

#include <bits/stdc++.h>
using namespace std;

const long long P = 1e9 + 7;

long long mu(long long a, long long b) {
    long long r = 1;
    for (a %= P; b; b /= 2, a = a * a % P) if (b & 1) r = r * a % P;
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
        sort(g.begin(), g.end());
        long long kq = m ? mu(k - 1, g[0][0] - 1) * mu(k - 1, n - g[m - 1][0]) % P : k * mu(k - 1, n - 1) % P, ng = mu(k, P - 2);
        for (int i = 1; i < m; i++) {
            long long d = g[i][0] - g[i - 1][0], e = d % 2 ? P - 1 : 1, x = mu(k - 1, d);
            x += g[i][1] == g[i - 1][1] ? e * (k - 1) % P : P - e;
            kq = kq * (x % P) % P * ng % P;
        }
        cout << kq << '\n';
    }
    return 0;
}
