// CHẬM: mỗi truy vấn loại 2 quy hoạch động O(n) trên dãy hiệu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    vector<long long> a(n + 2), d(n + 2, 0);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    for (int i = 1; i < n; i++) d[i] = a[i + 1] - a[i];

    while (q--) {
        int loai;
        scanf("%d", &loai);

        if (loai == 1) {
            int l, r;
            long long x;
            scanf("%d %d %lld", &l, &r, &x);
            d[l - 1] += x;
            if (r < n) d[r] -= x;
            continue;
        }

        long long khong = 0, co = 0;
        for (int i = 1; i < n; i++) {
            bool khac = i > 1 && ((d[i] > 0 && d[i - 1] < 0) || (d[i] < 0 && d[i - 1] > 0));
            long long moi = (khac ? khong : max(khong, co)) + llabs(d[i]);
            khong = max(khong, co);
            co = moi;
        }

        printf("%lld\n", max(khong, co));
    }

    return 0;
}
