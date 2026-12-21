// SWLIGHTS - loi giai trau: BFS tren moi trang thai (den toa nha, den hanh lang). Chi dung khi n + m <= 16.
#include <bits/stdc++.h>
#include <cassert>
using namespace std;

int main() {
    int t; scanf("%d", &t);
    while (t--) {
        int n, m; scanf("%d %d", &n, &m);
        vector<int> a(m), b(m), c(m), d(n);
        for (int i = 0; i < m; i++) { scanf("%d %d %d", &a[i], &b[i], &c[i]); a[i]--; b[i]--; }
        for (int i = 0; i < n; i++) scanf("%d", &d[i]);
        assert(n + m <= 16);
        int S = 1 << (n + m);
        int target = 0;
        for (int i = 0; i < n; i++) if (d[i]) target |= 1 << i;
        for (int i = 0; i < m; i++) if (c[i]) target |= 1 << (n + i);
        vector<int> par(S, -1), how(S, -1);
        vector<int> q = {0}; par[0] = 0;
        for (size_t qi = 0; qi < q.size() && par[target] < 0; qi++) {
            int st = q[qi];
            for (int v = 0; v < n; v++) for (int x = 0; x < 2; x++) {
                int ns = (st & ~(1 << v)) | (x << v);
                for (int i = 0; i < m; i++) {
                    int sa = ns >> a[i] & 1, sb = ns >> b[i] & 1;
                    if (sa == sb) ns = (ns & ~(1 << (n + i))) | (sa << (n + i));
                }
                if (par[ns] < 0) { par[ns] = st; how[ns] = v * 2 + x; q.push_back(ns); }
            }
        }
        if (par[target] < 0) { puts("NO"); continue; }
        vector<int> ops;
        for (int st = target; st != 0; st = par[st]) ops.push_back(how[st]);
        reverse(ops.begin(), ops.end());
        printf("YES\n%d\n", (int)ops.size());
        for (int o : ops) printf("%d %d\n", o / 2 + 1, o % 2);
    }
}
