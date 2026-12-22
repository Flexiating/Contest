// DISTANCE - khoang cach Manhattan lon nhat. O((N + T) log N).
// |dx| + |dy| = max(|d(x+y)|, |d(x-y)|), nen dap an = max(max(x+y) - min(x+y), max(x-y) - min(x-y)) tren [L, R].
// Bon cay phan doan (khong de quy) cho max/min cua x+y va x-y.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Node { ll a, b, c, d; };                    // max(x+y), min(x+y), max(x-y), min(x-y)
static inline Node mg(const Node &p, const Node &q) { return {max(p.a, q.a), min(p.b, q.b), max(p.c, q.c), min(p.d, q.d)}; }
int main() {
    int n; if (scanf("%d", &n) != 1) return 0;
    vector<Node> t(2 * n);
    auto leaf = [](ll x, ll y) { return Node{x + y, x + y, x - y, x - y}; };
    for (int i = 0; i < n; i++) { ll x, y; scanf("%lld %lld", &x, &y); t[n + i] = leaf(x, y); }
    for (int i = n - 1; i >= 1; i--) t[i] = mg(t[2 * i], t[2 * i + 1]);
    int q; scanf("%d", &q);
    while (q--) {
        char c; scanf(" %c", &c);
        if (c == 'U') {
            int i; ll x, y; scanf("%d %lld %lld", &i, &x, &y);
            i += n; t[i] = leaf(x, y);
            for (i /= 2; i >= 1; i /= 2) t[i] = mg(t[2 * i], t[2 * i + 1]);
        } else {
            int l, r; scanf("%d %d", &l, &r);
            const ll F = 4e18; Node s{-F, F, -F, F};
            for (l += n, r += n + 1; l < r; l /= 2, r /= 2) { if (l & 1) s = mg(s, t[l++]); if (r & 1) s = mg(s, t[--r]); }
            printf("%lld\n", max(s.a - s.b, s.c - s.d));
        }
    }
}
