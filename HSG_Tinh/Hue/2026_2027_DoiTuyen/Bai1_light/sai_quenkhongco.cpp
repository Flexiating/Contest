// Sai: khi đoạn không có đèn bật vẫn in đèn bật gần nhất bên trái.

#include <bits/stdc++.h>
using namespace std;

long long can(long long x) {
    long long r = sqrtl((long double)x);

    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;

    return r;
}

int main() {
    long long n;
    int q;
    cin >> n >> q;

    while (q--) {
        long long l, r;
        cin >> l >> r;
        cout << can(r) - can(l - 1) << ' ' << can(r) * can(r) << '\n';
    }

    return 0;
}
