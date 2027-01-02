// Trâu: thử mọi tập đoạn đường được sửa, O(2^n * m).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    if (n > 20) return 0;
    vector<long long> c(n);
    for (auto &x : c) cin >> x;
    vector<pair<int, long long>> d(m);
    for (auto &[mat, p] : d) {
        int l, r;
        cin >> l >> r >> p;
        mat = (1 << r) - (1 << (l - 1));
    }

    long long kq = 0;
    for (int s = 0; s < 1 << n; s++) {
        long long t = 0;
        for (int i = 0; i < n; i++) if (s >> i & 1) t -= c[i];
        for (auto [mat, p] : d) if ((s & mat) == mat) t += p;
        kq = max(kq, t);
    }
    cout << kq << '\n';
    return 0;
}
