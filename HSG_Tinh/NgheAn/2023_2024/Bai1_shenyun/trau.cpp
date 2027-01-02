// Trâu: thử từng nốt nhạc.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, x, y;
    cin >> n >> x >> y;

    long long dem = 0;

    for (long long i = 1; i <= n; i++) {
        if (i % x == 0 && i % y == 0) dem++;
    }

    cout << dem << endl;

    return 0;
}
