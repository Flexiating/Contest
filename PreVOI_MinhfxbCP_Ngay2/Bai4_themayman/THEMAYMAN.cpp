// THEMAYMAN - Thẻ may mắn. Lời giải đầy đủ, O(A log log A + N log N).
// Gọi e_p(i) là số mũ của số nguyên tố p trong a_1 a_2 ... a_i, LẤY DƯ cho K.
// Đoạn [l, r] may mắn <=> e_p(r) = e_p(l-1) với mọi p: đếm cặp tiền tố có véctơ số mũ giống nhau.
// Véctơ có tới 78498 thành phần nên không lưu, mà lưu mã băm H(i) = tổng e_p(i) * R_p (mod 2^61 - 1), R_p ngẫu nhiên.
// Khi thêm a_i chỉ các ước nguyên tố của a_i (nhiều nhất 7) đổi giá trị, nên cập nhật H trong O(log A).
// Hai véctơ khác nhau trùng mã với xác suất khoảng 2^-61; có 2 * 10^10 cặp nên vẫn an toàn.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int V = 1000000;
int spf[V + 1];   // spf[x]: ước nguyên tố nhỏ nhất của x
void sieve() {
    for (int i = 2; i <= V; i++) if (!spf[i])
        for (int j = i; j <= V; j += i) if (!spf[j]) spf[j] = i;
}

const ll MD = (1LL << 61) - 1;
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
