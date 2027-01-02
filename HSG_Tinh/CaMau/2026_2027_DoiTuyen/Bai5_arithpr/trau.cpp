// Giá thuê phòng - lời giải trâu O(N * Q * K): làm đúng như đề.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n;
    vector<long long> a(n + 1), d(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i] >> d[i];
    cin >> q;

    while (q--) {
        long long l, r, k, kq = 0;
        cin >> l >> r >> k;

        for (long long t = 0; t < k; t++) {
            long long re = LLONG_MAX;
            for (int i = l; i <= r; i++) re = min(re, a[i] + d[i] * t);
            kq = max(kq, re);
        }

        cout << kq << '\n';
    }
}
