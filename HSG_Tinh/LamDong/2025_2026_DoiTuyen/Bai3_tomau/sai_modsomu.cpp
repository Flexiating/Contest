// Sai: lấy số mũ theo mô đun 10^9 + 7. Muốn rút gọn số mũ phải lấy theo mô đun 10^9 + 6.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

long long luyThua(long long a, long long b) {
    long long k = 1;

    for (; b > 0; b /= 2) {
        if (b % 2) k = k * a % MOD;
        a = a * a % MOD;
    }

    return k;
}

int main() {
    long long r, c;
    cin >> r >> c;

    cout << luyThua(3, r + c) * luyThua(2, r * c % MOD) % MOD << endl;

    return 0;
}
