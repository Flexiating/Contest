// SAI: dùng sqrt kiểu double, lệch ở các số chính phương rất lớn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k, n, s = 1;
    cin >> k >> n;

    for (long long p = 2; p * p <= n; p++) {
        int c = 0;
        while (n % p == 0) n /= p, c ^= 1;
        if (c) s *= p;
    }

    s *= n;
    cout << (long long) sqrt((double) (k / s)) << '\n';
}
