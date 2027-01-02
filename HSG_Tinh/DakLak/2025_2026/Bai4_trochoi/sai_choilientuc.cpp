// Sai: chơi lần lượt từ đầu tới khi hết giờ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n, t, a, b;
    cin >> n >> t >> a >> b;

    long long tong = 0;

    for (int i = 0; i < n && t >= a; i++) {
        long long k;
        cin >> k;
        tong += k;
        t -= a;
    }

    cout << tong << endl;

    return 0;
}
