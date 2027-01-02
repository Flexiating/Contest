// Chiến thắng - công thức, O(1)
//
// 1^3 + 2^3 + ... + N^3 = (1 + 2 + ... + N)^2 = (N * (N + 1) / 2)^2.
//
// Trong N và N + 1 có một số chẵn: chia đôi số đó trước, rồi mới lấy dư và nhân.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 100'000'000;

int main() {
    long long n;
    cin >> n;

    long long a = n, b = n + 1;

    if (a % 2 == 0) a /= 2;
    else b /= 2;

    long long tong = (a % MOD) * (b % MOD) % MOD;

    cout << tong * tong % MOD << endl;

    return 0;
}
