// Trâu: thử từng số trong đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long l, r, a, b;
    cin >> l >> r >> a >> b;

    long long dem = 0;
    for (long long x = l; x <= r; x++) dem += (x % a == 0) != (x % b == 0);

    cout << dem << '\n';
    return 0;
}
