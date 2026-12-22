// DISTANCE - trau2 O(T * N): moi truy van duyet het doan [L, R], lay max/min cua x+y va x-y (cho test lon).
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    int n, q; scanf("%d", &n); vector<ll> u(n), v(n);
    for (int i = 0; i < n; i++) { ll x, y; scanf("%lld %lld", &x, &y); u[i] = x + y; v[i] = x - y; }
    scanf("%d", &q);
    while (q--) {
        char c; scanf(" %c", &c);
        if (c == 'U') { int i; ll x, y; scanf("%d %lld %lld", &i, &x, &y); u[i] = x + y; v[i] = x - y; }
        else {
            int l, r; scanf("%d %d", &l, &r); ll a = u[l], b = a, d = v[l], e = d;
            for (int i = l; i <= r; i++) { a = max(a, u[i]); b = min(b, u[i]); d = max(d, v[i]); e = min(e, v[i]); }
            printf("%lld\n", max(a - b, d - e));
        }
    }
}
