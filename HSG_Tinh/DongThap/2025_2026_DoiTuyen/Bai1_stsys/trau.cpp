// Lời giải trâu: mỗi truy vấn cộng mọi tích, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    while (q--) {
        int loai, x, y;
        scanf("%d %d %d", &loai, &x, &y);

        if (loai == 1) {
            a[x] = y;
            continue;
        }

        long long tong = 0;

        for (int i = x; i <= y; i++) {
            for (int j = i + 1; j <= y; j++) tong = (tong + a[i] * a[j]) % 1'000'000'007;
        }

        printf("%lld\n", tong);
    }

    return 0;
}
