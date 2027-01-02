// SAI: tính gcd cả đoạn, quên quyền loại một cảm biến.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    while (q--) {
        int loai, l, r;
        scanf("%d %d %d", &loai, &l, &r);

        long long x, g = 0;

        if (loai == 1) {
            scanf("%lld", &x);
            for (int i = l; i <= r; i++) a[i] += x;
        } else {
            for (int i = l; i <= r; i++) g = __gcd(g, a[i]);
            printf("%lld\n", g);
        }
    }
}
