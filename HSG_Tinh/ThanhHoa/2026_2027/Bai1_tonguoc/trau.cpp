// Lời giải trâu: tính tổng ước của từng số trong đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int q;
    cin >> q;

    while (q--) {
        long long l, r, dem = 0;
        cin >> l >> r;

        for (long long n = l; n <= r; n++) {
            long long tong = 0;

            for (long long d = 1; d * d <= n; d++) {
                if (n % d) continue;
                tong += d;
                if (d * d != n) tong += n / d;
            }

            dem += tong % 2;
        }

        cout << dem << '\n';
    }

    return 0;
}
