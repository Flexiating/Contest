// Chia hết - bội chung nhỏ nhất, O(log)
//
// Số chia hết cho cả a và b là bội của BCNN(a, b), nên đáp án là n / BCNN(a, b).
// BCNN có thể lên tới 10^36 nên phải tính bằng số nguyên 128 bit.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, a, b;
    cin >> n >> a >> b;

    __int128 boiChung = (__int128)(a / __gcd(a, b)) * b;

    cout << (long long)(n / boiChung) << endl;

    return 0;
}
