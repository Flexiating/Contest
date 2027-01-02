// Sai: chỉ tính các đường không có bước chéo.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long luyThua(long long x, long long mu) {
    long long kq = 1;

    for (x %= MOD; mu > 0; mu /= 2) {
        if (mu % 2 == 1) kq = kq * x % MOD;
        x = x * x % MOD;
    }

    return kq;
}

int main() {
    long long n, m, a, b, c;
    cin >> n >> m >> a >> b >> c;

    long long tu = 1, mau = 1;

    for (long long i = 1; i <= n; i++) {
        tu = tu * ((m + i) % MOD) % MOD;
        mau = mau * i % MOD;
    }

    cout << tu * luyThua(mau, MOD - 2) % MOD * luyThua(a, n) % MOD * luyThua(b, m) % MOD << endl;

    return 0;
}
