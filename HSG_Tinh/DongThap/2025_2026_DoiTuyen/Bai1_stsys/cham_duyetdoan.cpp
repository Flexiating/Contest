// CHẬM: mỗi truy vấn duyệt cả đoạn một lần, O(n * q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1'000'000'007;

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

        long long ketQua = 0, tongTruoc = 0;

        for (int i = x; i <= y; i++) {
            ketQua = (ketQua + tongTruoc * a[i]) % MOD;
            tongTruoc = (tongTruoc + a[i]) % MOD;
        }

        printf("%lld\n", ketQua);
    }

    return 0;
}
