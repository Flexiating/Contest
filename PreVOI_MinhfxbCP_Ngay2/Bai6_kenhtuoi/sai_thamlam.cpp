// CỐ Ý SAI, dùng để thử độ mạnh của test: tham lam: chỉ hạ con xuống theo cha, không bao giờ nâng cha.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("kenhtuoi.inp", "r")) { freopen("kenhtuoi.inp", "r", stdin); freopen("kenhtuoi.out", "w", stdout); }
    int n; cin >> n;
    vector<int> p(n + 1); vector<ll> a(n + 1), w(n + 1), D(n + 1);
    cin >> a[1] >> w[1];
    for (int v = 2; v <= n; v++) { ll d; cin >> p[v] >> d >> a[v] >> w[v]; D[v] = D[p[v]] + d; a[v] += D[v]; }
    ll res = 0; for (int v = 2; v <= n; v++) if (a[v] > a[p[v]]) { res += w[v] * (a[v] - a[p[v]]); a[v] = a[p[v]]; }
    cout << res << "\n"; return 0;
    vector<priority_queue<pair<ll, ll>>> h(n + 1);
    ll ans = 0;
    for (int v = n; v >= 1; v--) {
        auto &H = h[v];
        H.push({a[v], 2 * w[v]});
        ans -= w[v] * a[v];
        for (ll need = w[v]; need > 0; ) {
            auto [q, c] = H.top(); H.pop();
            ll t = min(c, need);
            ans += t * q; need -= t;
            if (c > t) H.push({q, c - t});
        }
        if (v == 1) break;
        auto &P = h[p[v]];
        if (P.size() < H.size()) swap(P, H);
        while (!H.empty()) { P.push(H.top()); H.pop(); }
    }
    cout << ans << "\n";
}
