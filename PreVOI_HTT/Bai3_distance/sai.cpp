// DISTANCE - loi giai SAI de kiem tra test (tham so mode): 1 = hieu tinh bang int 32 bit, 2 = bo qua thao tac U,
// 3 = chi xet x+y (quen x-y), 4 = lay (max x - min x) + (max y - min y).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Node { ll v[4]; };                          // max cua: mode 4: x, -x, y, -y; con lai: x+y, -(x+y), x-y, -(x-y)
int main(int argc, char **argv) {
    int mode = atoi(argv[1]), n; scanf("%d", &n); vector<Node> t(2 * n);
    auto leaf = [&](ll x, ll y) { return mode == 4 ? Node{{x, -x, y, -y}} : Node{{x + y, -x - y, x - y, y - x}}; };
    auto mg = [](const Node &p, const Node &q) { Node r; for (int i = 0; i < 4; i++) r.v[i] = max(p.v[i], q.v[i]); return r; };
    for (int i = 0; i < n; i++) { ll x, y; scanf("%lld %lld", &x, &y); t[n + i] = leaf(x, y); }
    for (int i = n - 1; i >= 1; i--) t[i] = mg(t[2 * i], t[2 * i + 1]);
    int q; scanf("%d", &q);
    while (q--) {
        char c; scanf(" %c", &c);
        if (c == 'U') { int i; ll x, y; scanf("%d %lld %lld", &i, &x, &y); if (mode == 2) continue; i += n; t[i] = leaf(x, y); for (i /= 2; i >= 1; i /= 2) t[i] = mg(t[2 * i], t[2 * i + 1]); }
        else {
            int l, r; scanf("%d %d", &l, &r); const ll F = -4e18; Node s{{F, F, F, F}};
            for (l += n, r += n + 1; l < r; l /= 2, r /= 2) { if (l & 1) s = mg(s, t[l++]); if (r & 1) s = mg(s, t[--r]); }
            ll A = s.v[0] + s.v[1], B = s.v[2] + s.v[3];
            if (mode == 1) printf("%d\n", max((int)A, (int)B)); else if (mode == 3) printf("%lld\n", A); else if (mode == 4) printf("%lld\n", A + B); else printf("%lld\n", max(A, B));
        }
    }
}
