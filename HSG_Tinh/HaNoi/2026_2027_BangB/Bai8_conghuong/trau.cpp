// Cộng hưởng - lời giải trâu O(N * Q): gcd tiền tố và hậu tố cho từng câu hỏi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    vector<long long> a(n + 2);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    while (q--) {
        int loai, l, r;
        scanf("%d %d %d", &loai, &l, &r);

        if (loai == 1) {
            long long x;
            scanf("%lld", &x);

            for (int i = l; i <= r; i++) a[i] += x;
            continue;
        }

        vector<long long> sau(r - l + 3, 0);

        for (int i = r; i >= l; i--) sau[i - l] = __gcd(sau[i - l + 1], a[i]);

        long long truoc = 0, tot = sau[0];

        for (int i = l; i <= r && l < r; i++) {
            tot = max(tot, __gcd(truoc, sau[i - l + 1]));
            truoc = __gcd(truoc, a[i]);
        }

        printf("%lld\n", tot);
    }

    return 0;
}
