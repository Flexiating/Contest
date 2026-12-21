// AMUSEPARK - Cong vien giai tri. O(3^n).
//
// Dao huong tat ca mang bien mot phuong an hop le chi phi c thanh mot phuong an hop le chi phi m - c,
// nen tong chi phi = (so phuong an hop le) * m / 2. So phuong an hop le = so cach dinh huong khong
// chu trinh cua do thi vo huong, dem bang bao ham - loai tru theo tap cac dinh "nguon" (doc lap):
//   f(S) = sum_{T con S, T != rong, T doc lap} (-1)^(|T|+1) * f(S \ T),  f(rong) = 1.
#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007;

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> adj(n, 0);
    for (int i = 0; i < m; i++) {
        int a, b; scanf("%d %d", &a, &b); a--; b--;
        adj[a] |= 1 << b; adj[b] |= 1 << a;
    }
    int full = 1 << n;
    vector<signed char> sg(full, 0);  // +1 / -1 neu T doc lap (theo |T| le / chan), 0 neu khong
    vector<char> indep(full, 0);
    indep[0] = 1;
    for (int T = 1; T < full; T++) {
        int v = __builtin_ctz(T), R = T & (T - 1);
        indep[T] = indep[R] && !(adj[v] & R);
        if (indep[T]) sg[T] = (__builtin_popcount(T) & 1) ? 1 : -1;
    }
    vector<long long> f(full, 0);
    f[0] = 1;
    for (int S = 1; S < full; S++) {
        long long acc = 0;
        for (int T = S; T; T = (T - 1) & S)
            if (sg[T]) acc += sg[T] * f[S ^ T];
        acc %= MOD;
        if (acc < 0) acc += MOD;
        f[S] = acc;
    }
    long long inv2 = (MOD + 1) / 2;
    printf("%lld\n", f[full - 1] * (m % MOD) % MOD * inv2 % MOD);
}
