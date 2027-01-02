// Lời giải trâu: quy hoạch động O(n^2) cho mỗi truy vấn loại 2, theo đúng đề.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    scanf("%d %d", &n, &q);

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);

    while (q--) {
        int loai;
        scanf("%d", &loai);

        if (loai == 1) {
            int l, r;
            long long x;
            scanf("%d %d %lld", &l, &r, &x);

            for (int i = l; i <= r; i++) a[i] += x;
            continue;
        }

        vector<long long> f(n + 1, 0);    // f[i]: kết quả cho i phần tử đầu

        for (int i = 1; i <= n; i++) {
            long long lon = a[i], nho = a[i];

            for (int j = i; j >= 1; j--) {
                lon = max(lon, a[j]);
                nho = min(nho, a[j]);
                f[i] = max(f[i], f[j - 1] + lon - nho);
            }
        }

        printf("%lld\n", f[n]);
    }

    return 0;
}
