// CỐ Ý SAI, dùng để thử độ mạnh của test: mã băm chỉ 32 bit, trùng mã theo nghịch lí ngày sinh.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int V = 1000000;
int spf[V + 1];   // spf[x]: ước nguyên tố nhỏ nhất của x
void sieve() {
    for (int i = 2; i <= V; i++) if (!spf[i])
        for (int j = i; j <= V; j += i) if (!spf[j]) spf[j] = i;
}

const ll MD = 1000000007;
ll e[V + 1], R[V + 1];
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("themayman.inp", "r")) { freopen("themayman.inp", "r", stdin); freopen("themayman.out", "w", stdout); }
    sieve();
    mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    for (int i = 0; i <= V; i++) R[i] = rng() % MD;
    int n; ll K; cin >> n >> K;
    vector<ll> h(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        int x; cin >> x;
        ll cur = h[i - 1];
        while (x > 1) {
            int p = spf[x], c = 0;
            while (x % p == 0) { x /= p; c++; }
            ll moi = (e[p] + c) % K;              // lấy dư TRƯỚC khi băm
            ll d = moi - e[p]; e[p] = moi;
            if (d < 0) d += MD;
            cur = (cur + (ll)((__int128)d * R[p] % MD)) % MD;
        }
        h[i] = cur;
    }
    sort(h.begin(), h.end());
    ll ans = 0;
    for (int i = 0, j; i <= n; i = j) {
        for (j = i; j <= n && h[j] == h[i]; j++);
        ans += (ll)(j - i) * (j - i - 1) / 2;
    }
    cout << ans << "\n";
}
