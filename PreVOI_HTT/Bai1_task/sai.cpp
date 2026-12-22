// TASK - loi giai SAI de kiem tra test (tham so mode): 1 = dp chia de tri (gia su vi tri cat toi uu don dieu),
// 2 = trau O(n^2 k) in ket qua int 32 bit (chi dung cho test nho), 3 = tham lam: moi lan cat o vi tri lam chi phi
// tang it nhat, 4 = chi thu 40 vi tri cat gan nhat.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n, k; vector<ll> a, b, d, e; vector<vector<ll>> A, B;
ll cost(int l, int r) { int g = __lg(r - l + 1); return max(A[g][l], A[g][r - (1 << g) + 1]) + max(B[g][l], B[g][r - (1 << g) + 1]); }
void dc(int l, int r, int x, int y) {
    if (l > r) return; int m = (l + r) / 2, o = x; e[m] = 1e18;
    for (int p = x; p <= min(y, m - 1); p++) { ll v = d[p] + cost(p + 1, m); if (v < e[m]) e[m] = v, o = p; }
    dc(l, m - 1, x, o); dc(m + 1, r, o, y);
}
int main(int argc, char **argv) {
    int mode = atoi(argv[1]); scanf("%d %d", &n, &k); a.assign(n + 1, 0); b = a;
    for (int i = 1; i <= n; i++) scanf("%lld", &a[i]);
    for (int i = 1; i <= n; i++) scanf("%lld", &b[i]);
    A.assign(18, a); B.assign(18, b);
    for (int g = 1; g < 18; g++) for (int i = 1; i + (1 << g) - 1 <= n; i++) { A[g][i] = max(A[g - 1][i], A[g - 1][i + (1 << (g - 1))]); B[g][i] = max(B[g - 1][i], B[g - 1][i + (1 << (g - 1))]); }
    if (mode == 3) {
        set<int> cut = {0, n}; ll tot = cost(1, n);
        for (int j = 1; j < k; j++) {
            ll bv = 4e18; int bp = -1;
            for (auto it = cut.begin(); next(it) != cut.end(); ++it) { int l = *it, r = *next(it); for (int p = l + 1; p < r; p++) { ll v = cost(l + 1, p) + cost(p + 1, r) - cost(l + 1, r); if (v < bv) bv = v, bp = p; } }
            cut.insert(bp); tot += bv;
        }
        printf("%lld\n", tot); return 0;
    }
    d.assign(n + 1, 1e18); d[0] = 0; e = d;
    for (int j = 1; j <= k; j++) {
        e.assign(n + 1, 1e18);
        if (mode == 2) { for (int i = 1; i <= n; i++) for (int p = 0; p < i; p++) e[i] = min(e[i], d[p] + cost(p + 1, i)); }
        else if (mode == 4) { for (int i = 1; i <= n; i++) for (int p = max(0, i - 40); p < i; p++) e[i] = min(e[i], d[p] + cost(p + 1, i)); }
        else dc(1, n, 0, n - 1);
        for (auto &v : e) v = min(v, (ll)1e18);
        d = e;
    }
    if (mode == 2) printf("%d\n", (int)d[n]); else printf("%lld\n", d[n]);
}
