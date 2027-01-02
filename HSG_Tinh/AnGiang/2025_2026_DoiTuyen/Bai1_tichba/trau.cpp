// Lời giải trâu: thử mọi bộ ba.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    while (q--) {
        int l, r;
        scanf("%d %d", &l, &r);

        long long tot = LLONG_MIN;

        for (int i = l; i <= r; i++) {
            for (int j = i + 1; j <= r; j++) {
                for (int k = j + 1; k <= r; k++) tot = max(tot, a[i] * a[j] * a[k]);
            }
        }

        printf("%lld\n", tot);
    }

    return 0;
}
