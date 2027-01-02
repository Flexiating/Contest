// Xếp hàng - lời giải trâu O(2^N * N): thử mọi tập bị xoá.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for (int &x : a) cin >> x;
    if (n > 22) { for (;;) ; }

    pair<int, int> kq = {n + 1, 0};

    for (int m = 0; m < 1 << n; m++) {
        vector<int> b;
        for (int i = 0; i < n; i++) if (m >> i & 1) b.push_back(a[i]);
        int t = n - b.size(), l = b.size();
        for (int i = 0; i < l / 2; i++) t += b[i] != b[l - 1 - i];
        kq = min(kq, {t, -l});
    }

    cout << kq.first << '\n' << -kq.second << '\n';
}
