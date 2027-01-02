// Giáo sư Siêu Năng - lời giải trâu: đếm ước của từng số.

#include <bits/stdc++.h>
using namespace std;

int soUoc(long long x) {
    int d = 1;
    for (long long p = 2; p * p <= x; p++) { int e = 1; while (x % p == 0) x /= p, e++; d *= e; }
    return x > 1 ? 2 * d : d;
}

int main() {
    int t;
    cin >> t;
    while (t--) {
        long long a, b, kq = 0;
        cin >> a >> b;
        for (long long x = a; x <= b; x++) {
            int d = soUoc(x);
            bool nt = d > 1;
            for (int i = 2; i * i <= d; i++) nt &= d % i != 0;
            kq += nt && (d > 2 || a <= 1000000);
        }
        cout << kq << '\n';
    }
}
