// Số đặc biệt - lời giải trâu: duyệt từng số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long l, r, dem = 0;
    cin >> l >> r;

    for (long long x = l; x <= r; x++) {
        int t = 0;
        for (long long y = x; y; y /= 10) t += y % 10;

        bool ok = t > 1;
        for (int i = 2; i < t; i++) if (t % i == 0) ok = false;

        dem += ok;
    }

    cout << dem << '\n';
}
