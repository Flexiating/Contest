// Hàng rào - lời giải trâu O(K): thử từng M.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long k, n, dem = 0;
    cin >> k >> n;

    for (long long m = 1; m <= k; m++) {
        long long r = llround(sqrt((double) n * m));
        dem += r * r == n * m;
    }

    cout << dem << '\n';
}
