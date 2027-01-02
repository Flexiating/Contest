// Lời giải trâu: thử mọi ước nhỏ hơn của từng số, O(R^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int l, r, dem = 0;
    cin >> l >> r;

    for (int x = l; x <= r; x++) {
        long long tong = 0;

        for (int i = 1; i < x; i++) {
            if (x % i == 0) tong += i;
        }

        dem += tong > x;
    }

    cout << dem << endl;

    return 0;
}
