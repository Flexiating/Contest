// CHẬM: mỗi truy vấn duyệt lại cả đoạn, O(N * Q). Đủ cho phần có Q = 100.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%d", &a[i]);

    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);

        long long x = -1e9, y = -1e9, z = -1e9, u = 1e9, v = 1e9;

        for (int i = l; i <= r; i++) {
            long long t = a[i];

            if (t > x) z = y, y = x, x = t;
            else if (t > y) z = y, y = t;
            else if (t > z) z = t;

            if (t < u) v = u, u = t;
            else if (t < v) v = t;
        }

        printf("%lld\n", max(x * y * z, x * u * v));
    }

    return 0;
}
