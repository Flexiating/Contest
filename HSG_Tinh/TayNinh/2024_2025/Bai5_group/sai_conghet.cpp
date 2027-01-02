// SAI: cộng mọi |a_(i+1) - a_i|, như thể một phần tử được ở trong hai nhóm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    vector<long long> a(n + 2), d(n + 2, 0);
    long long tong = 0;

    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    for (int i = 1; i < n; i++) d[i] = a[i + 1] - a[i], tong += llabs(d[i]);

    while (q--) {
        int loai;
        scanf("%d", &loai);

        if (loai == 1) {
            int l, r;
            long long x;
            scanf("%d %d %lld", &l, &r, &x);

            if (l > 1) tong -= llabs(d[l - 1]), d[l - 1] += x, tong += llabs(d[l - 1]);
            if (r < n) tong -= llabs(d[r]), d[r] -= x, tong += llabs(d[r]);
        } else {
            printf("%lld\n", tong);
        }
    }

    return 0;
}
