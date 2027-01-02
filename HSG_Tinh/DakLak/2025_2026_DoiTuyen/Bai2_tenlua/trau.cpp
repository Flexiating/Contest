// Trâu: thử mọi tổ hợp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long P;
    cin >> n >> P;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    vector<bool> thietYeu(n, false);

    for (long long tap = 0; tap < (1LL << n); tap++) {
        long long tong = 0;
        for (int i = 0; i < n; i++) if (tap >> i & 1) tong += a[i];

        if (tong < P) continue;

        for (int i = 0; i < n; i++) {
            if ((tap >> i & 1) && tong - a[i] < P) thietYeu[i] = true;
        }
    }

    for (int i = 0; i < n; i++) if (thietYeu[i]) cout << i + 1 << ' ';
    cout << endl;

    return 0;
}
