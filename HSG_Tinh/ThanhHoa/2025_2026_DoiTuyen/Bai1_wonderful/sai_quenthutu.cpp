// Sai: cặp đoạn rời nhau (I, J) và (J, I) chỉ được tính một lần.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 998244353;

int main() {
    long long n;
    cin >> n;

    vector<long long> gt(n + 1, 1);
    for (int i = 1; i <= n; i++) gt[i] = gt[i - 1] * i % MOD;

    long long dapAn = 0, giao = 1;

    for (long long u = 1; u <= n; u++) {
        if (u > 1) giao = ((giao + ((u - 1) % 2 == 0 ? 4 : -4) * (u - 1)) % MOD + MOD) % MOD;

        long long roi = (u - 1) * ((n - u + 2) * (n - u + 1) / 2 % MOD) % MOD;
        if (u % 2 == 1) roi = (MOD - roi) % MOD;

        dapAn = (dapAn + gt[n - u] * (((n - u + 1) * giao + roi) % MOD)) % MOD;
    }

    cout << dapAn << endl;

    return 0;
}
