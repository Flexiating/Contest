// Phân hoạch xor - lời giải trâu O(K * N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<long long> f(n + 1, 0);
    f[0] = 1;

    while (k--) {
        int l, r;
        cin >> l >> r;
        vector<long long> g(n + 1, 0);

        for (int j = 1; j <= n; j++) {
            int x = 0;
            for (int p = j; p >= 1; p--) {
                x ^= a[p];
                if (l <= x && x <= r) g[j] += f[p - 1];
            }
            g[j] %= 1000000007;
        }

        f = g;
    }

    cout << f[n] << '\n';
}
