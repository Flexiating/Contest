// SAI: chỉ xét ước nguyên tố lớn nhất của a.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);
    while (t--) {
        long long a, k, q = 0, e = 0;
        scanf("%lld %lld", &a, &k);
        for (long long p = 2; p * p <= a; p++) if (a % p == 0) { q = p, e = 0; while (a % p == 0) a /= p, e++; }
        if (a > 1) { if (a == q) e++; else q = a, e = 1; }
        long long l = 0, h = q * e * k;
        while (l < h) { long long m = (l + h) / 2, s = 0; for (long long x = m; x; x /= q) s += x / q; if (s >= e * k) h = m; else l = m + 1; }
        printf("%lld\n", l);
    }
}
