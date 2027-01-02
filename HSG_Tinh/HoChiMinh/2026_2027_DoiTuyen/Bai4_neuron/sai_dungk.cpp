// SAI: đòi đúng K nơ-ron đầu ra được kích hoạt, trong khi đề cho phép nhiều hơn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int l, k;
    cin >> l >> k;
    vector<int> n(l);
    for (int &x : n) cin >> x;
    vector<int> f(1 << n[0]);
    for (int s = 0; s < (int) f.size(); s++) f[s] = __builtin_popcount(s);

    for (int i = 0; i + 1 < l; i++) {
        vector<int> d(n[i + 1]), g(1 << n[i + 1], 99);
        for (int u = 0; u < n[i]; u++) for (int &x : d) { int w; cin >> w; x |= (w == 1) << u; }
        for (int s = 0; s < (int) f.size(); s++) {
            if (f[s] == 99) continue;
            int t = 0;
            for (int v = 0; v < n[i + 1]; v++) t |= (2 * __builtin_popcount(s & d[v]) > __builtin_popcount(s)) << v;
            g[t] = min(g[t], f[s]);
        }
        f = g;
    }

    int kq = 99;
    for (int s = 0; s < (int) f.size(); s++) if (__builtin_popcount(s) == k) kq = min(kq, f[s]);
    cout << (kq == 99 ? -1 : kq) << '\n';
}
