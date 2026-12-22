// TASK - trau O(n^2 k): dp truc tiep theo dinh nghia, keo max sang trai.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, k; scanf("%d %d", &n, &k);
    vector<ll> a(n + 1), b(n + 1), d(n + 1, 1e18), e(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    for (int i = 1; i <= n; i++) scanf("%lld", &b[i]);
    d[0] = 0;
    for (int j = 1; j <= k; j++) {
        fill(e.begin(), e.end(), (ll)1e18);
        for (int i = j; i <= n; i++) {
            ll x = 0, y = 0;
            for (int p = i - 1; p >= j - 1; p--) { x = max(x, a[p + 1]); y = max(y, b[p + 1]); e[i] = min(e[i], d[p] + x + y); }
        }
        d = e;
    }
    printf("%lld\n", d[n]);
}
