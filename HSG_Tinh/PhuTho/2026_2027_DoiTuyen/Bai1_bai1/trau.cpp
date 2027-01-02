// Trâu: thử mọi tập vị trí, O(2^n * n).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    if (n > 20) return 0;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    long long kq = -1;
    for (int s = 0; s < 1 << n; s++) {
        if (s & s >> 1) continue;
        long long t = 0;
        for (int i = 0; i < n; i++) if (s >> i & 1) t += a[i];
        if (t % 2) kq = max(kq, t);
    }
    cout << kq << '\n';
    return 0;
}
