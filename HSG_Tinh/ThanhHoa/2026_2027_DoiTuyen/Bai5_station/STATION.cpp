// Đặt trạm - quy hoạch động và bao lồi, O(nK)
//
// Kí hiệu W[i] = w_1 + ... + w_i và P[i] = w_1 x_1 + ... + w_i x_i.
//
// Xét nhóm gồm các dân cư l..r, trạm đặt ở j (l <= j <= r). Chi phí tách được thành hai nửa:
//   - bên trái:  x_j (W[j] - W[l-1]) - (P[j] - P[l-1]);
//   - bên phải:  (P[r] - P[j]) - x_j (W[r] - W[j]).
//
// Gọi f[r] là chi phí nhỏ nhất khi r người đầu đã chia thành một số nhóm. Với mỗi nhóm mới:
//   g[j]   = c_j + x_j W[j] - P[j] + min theo l của (f[l-1] + P[l-1] - W[l-1] x_j);
//   f'[r]  = P[r] + min theo j của (g[j] - P[j] + x_j W[j] - x_j W[r]).
//
// Cả hai đều là bài toán tìm đường thẳng thấp nhất, hệ số góc giảm dần và điểm hỏi tăng dần,
// nên dùng bao lồi với con trỏ chạy.

#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const ll VO_CUNG = 4e18;

struct BaoLoi {
    vector<pair<ll, ll>> duong;    // đường thẳng y = a x + b
    size_t conTro = 0;

    void xoaHet() {
        duong.clear();
        conTro = 0;
    }

    // Đường giữa m thừa khi nó không thấp hơn cả hai đường l và r ở bất kì đâu
    static bool thua(pair<ll, ll> l, pair<ll, ll> m, pair<ll, ll> r) {
        return (__int128)(m.second - l.second) * (m.first - r.first)
               >= (__int128)(r.second - m.second) * (l.first - m.first);
    }

    void them(ll a, ll b) {
        pair<ll, ll> moi = {a, b};

        while (duong.size() >= 2 && thua(duong[duong.size() - 2], duong.back(), moi)) {
            duong.pop_back();
        }

        duong.push_back(moi);
        conTro = min(conTro, duong.size() - 1);
    }

    ll hoi(ll x) {
        auto giaTri = [&](size_t i) { return duong[i].first * x + duong[i].second; };

        while (conTro + 1 < duong.size() && giaTri(conTro + 1) <= giaTri(conTro)) conTro++;

        return giaTri(conTro);
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, K;
    cin >> n >> K;

    vector<ll> x(n + 1), w(n + 1), c(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 1; i <= n; i++) cin >> c[i];

    vector<ll> W(n + 1, 0), P(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        W[i] = W[i - 1] + w[i];
        P[i] = P[i - 1] + w[i] * x[i];
    }

    vector<ll> f(n + 1, VO_CUNG);
    f[0] = 0;

    BaoLoi baoTrai, baoPhai;

    for (int nhom = 1; nhom <= K; nhom++) {
        vector<ll> moi(n + 1, VO_CUNG);

        baoTrai.xoaHet();
        baoPhai.xoaHet();

        for (int i = 1; i <= n; i++) {
            if (f[i - 1] < VO_CUNG) baoTrai.them(-W[i - 1], f[i - 1] + P[i - 1]);
            if (baoTrai.duong.empty()) continue;

            ll g = c[i] + x[i] * W[i] - P[i] + baoTrai.hoi(x[i]);
            baoPhai.them(-x[i], g - P[i] + x[i] * W[i]);

            moi[i] = P[i] + baoPhai.hoi(W[i]);
        }

        f = moi;
    }

    cout << f[n] << endl;

    return 0;
}
