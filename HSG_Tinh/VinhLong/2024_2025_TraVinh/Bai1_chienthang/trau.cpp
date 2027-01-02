// Lời giải trâu: cộng từng khối lập phương.

#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 100'000'000;

    long long n, tong = 0;
    cin >> n;

    for (long long i = 1; i <= n; i++) {
        long long x = i % MOD;
        tong = (tong + x * x % MOD * x) % MOD;
    }

    cout << tong << endl;

    return 0;
}
