// Sai: chỉ đếm số chính phương, quên các số gấp đôi số chính phương.

#include <bits/stdc++.h>
using namespace std;

long long can(long long x) {
    long long r = sqrtl((long double)x);

    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;

    return r;
}

int main() {
    int q;
    cin >> q;

    while (q--) {
        long long l, r;
        cin >> l >> r;
        cout << can(r) - can(l - 1) << '\n';
    }

    return 0;
}
