// AMUSEPARK - loi giai trau: thu moi tap mang bi dao (2^m, dung khi m <= 22), kiem tra khong chu trinh, cong chi phi.
#include <bits/stdc++.h>
#include <cassert>
using namespace std;
const long long MOD = 1000000007;

int main() {
    int n, m; scanf("%d %d", &n, &m);
    vector<int> a(m), b(m);
    for (int i = 0; i < m; i++) { scanf("%d %d", &a[i], &b[i]); a[i]--; b[i]--; }
    assert(m <= 22);
    long long total = 0;
    for (int mask = 0; mask < (1 << m); mask++) {
        vector<int> out(n, 0);
        for (int i = 0; i < m; i++) {
            int u = a[i], v = b[i];
            if (mask >> i & 1) swap(u, v);
            out[u] |= 1 << v;
        }
        int left = (1 << n) - 1;  // bo dan cac dinh khong co cung ra toi tap con lai
        bool ok = true;
        while (left) {
            int pick = -1;
            for (int v = 0; v < n; v++) if ((left >> v & 1) && !(out[v] & left)) { pick = v; break; }
            if (pick < 0) { ok = false; break; }
            left &= ~(1 << pick);
        }
        if (ok) total += __builtin_popcount(mask);
    }
    printf("%lld\n", total % MOD);
}
