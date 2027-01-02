// Trâu: duyệt từng số trong đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;
    while (t--) {
        int a, b, dem = 0;
        long long tong = 0;
        cin >> a >> b;
        for (int x = a; x <= b; x++) {
            int c = llround(sqrt(x)), s = 0;
            if (c * c != x) continue;
            tong += x;
            for (int d = 1; d <= x; d++) if (x % d == 0) s += d;
            bool nt = s > 1;
            for (int d = 2; d < s && nt; d++) nt = s % d;
            dem += nt;
        }
        cout << tong << ' ' << dem << '\n';
    }
    return 0;
}
