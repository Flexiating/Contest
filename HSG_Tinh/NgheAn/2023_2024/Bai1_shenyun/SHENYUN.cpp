// ShenYun - bội chung nhỏ nhất, O(log)
//
// Nốt nhạc hài hoà với cả hai người có cao độ chia hết cho cả x và y, tức là chia hết cho BCNN(x, y).
// BCNN có thể lên tới 10^24 nên tính bằng số nguyên 128 bit.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, x, y;
    cin >> n >> x >> y;

    __int128 boiChung = (__int128)(x / __gcd(x, y)) * y;

    cout << (long long)(n / boiChung) << endl;

    return 0;
}
