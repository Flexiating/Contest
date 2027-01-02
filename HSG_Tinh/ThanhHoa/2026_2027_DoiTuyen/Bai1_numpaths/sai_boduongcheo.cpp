// Sai: bỏ quên các bước chéo.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long luyThua(long long a, long long b) {
    long long r = 1;
    a %= MOD;

    for (; b > 0; b >>= 1) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
    }

    return r;
}

int main() {
    long long n, m, A, B, C;
    cin >> n >> m >> A >> B >> C;

    long long tu = 1, mau = 1;

    for (long long i = 1; i <= n; i++) {
        tu = tu * (m + i) % MOD;
        mau = mau * i % MOD;
    }

    cout << tu * luyThua(mau, MOD - 2) % MOD * luyThua(A, n) % MOD * luyThua(B, m) % MOD << endl;

    return 0;
}
