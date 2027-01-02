// SAI: lấy dư rồi mới chia đôi như số nguyên thường.

#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1'000'000'007;

    int n, q;
    scanf("%d %d", &n, &q);

    vector<long long> a(n + 1), s(n + 1, 0), b(n + 1, 0);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    auto cong = [&](vector<long long> &cay, int i, long long x) {
        for (; i <= n; i += i & -i) cay[i] += x;
    };
    auto lay = [&](vector<long long> &cay, int i) {
        long long t = 0;
        for (; i > 0; i -= i & -i) t += cay[i];
        return t;
    };

    for (int i = 1; i <= n; i++) cong(s, i, a[i]), cong(b, i, a[i] * a[i]);

    while (q--) {
        int loai, x, y;
        scanf("%d %d %d", &loai, &x, &y);

        if (loai == 1) {
            cong(s, x, y - a[x]);
            cong(b, x, 1LL * y * y - a[x] * a[x]);
            a[x] = y;
        } else {
            long long t = (lay(s, y) - lay(s, x - 1)) % MOD;
            long long u = (lay(b, y) - lay(b, x - 1)) % MOD;
            printf("%lld\n", (t * t % MOD - u + MOD) % MOD / 2);
        }
    }

    return 0;
}
