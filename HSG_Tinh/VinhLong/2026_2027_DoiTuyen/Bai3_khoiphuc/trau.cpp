// Khôi phục tín hiệu - lời giải trâu: tăng n cho tới khi đủ số mũ của từng ước nguyên tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long a, k, kq = 0;
        cin >> a >> k;
        for (long long p = 2; p <= a; p++) if (a % p == 0) {
            long long can = 0, n = 0;
            while (a % p == 0) a /= p, can += k;
            while (can > 0) { n += p; for (long long x = n; x % p == 0; x /= p) can--; }
            kq = max(kq, n);
        }
        cout << kq << '\n';
    }
}
