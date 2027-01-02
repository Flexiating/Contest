// CHẬM: chỉ xét ngày cuối nhưng duyệt cả đoạn, O(N * Q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d", &n);
    vector<long long> a(n + 1), d(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld %lld", &a[i], &d[i]);
    scanf("%d", &q);
    while (q--) {
        long long l, r, k, kq = LLONG_MAX;
        scanf("%lld %lld %lld", &l, &r, &k);
        for (int i = l; i <= r; i++) kq = min(kq, a[i] + d[i] * (k - 1));
        printf("%lld\n", kq);
    }
}
