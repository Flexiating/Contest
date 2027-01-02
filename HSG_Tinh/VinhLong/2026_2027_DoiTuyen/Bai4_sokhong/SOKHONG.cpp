// Mã hoá không gian - O(log N)
//
// Trong N! có nhiều thừa số 2 hơn thừa số 5, nên số chữ số 0 tận cùng bằng số mũ
// của 5: N/5 + N/25 + N/125 + ...

#include <bits/stdc++.h>
using namespace std;

int main() {
    const long long MOD = 1'000'000'007;

    long long n;
    cin >> n;

    long long dapAn = 0;

    while (n > 0) {
        n /= 5;
        dapAn += n % MOD;
    }

    cout << dapAn % MOD << '\n';

    return 0;
}
