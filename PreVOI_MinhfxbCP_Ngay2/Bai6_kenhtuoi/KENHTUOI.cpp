// KENHTUOI - Kênh tưới. Lời giải đầy đủ, O(N log^2 N).
// 1) Đổi biến: D(v) = tổng d từ hồ 1 tới v, a'_v = a_v + D(v), h'_v = h_v + D(v). Điều kiện thành h'_cha >= h'_con.
// 2) Hàm g_v(x) = chi phí nhỏ nhất của cây con gốc v khi h'_v <= x: hàm lồi, không tăng, gấp khúc.
// Lưu g_v bằng một heap max các cặp (điểm gãy, độ thay đổi hệ số góc); bên phải mọi điểm gãy thì g_v là hằng số.
// 3) Tại v: cộng hàm của các con (gộp heap, nhỏ đổ vào lớn), cộng w|x - a'| bằng điểm gãy (a', 2w), rồi san phẳng
//    phần đi lên: lấy các điểm gãy lớn nhất ra cho đủ tổng trọng số w (điểm gãy cuối có thể chỉ lấy một phần).
//    Chi phí nhỏ nhất tăng thêm: tổng (trọng số lấy ra * vị trí) - w*a'.
// Đáp án tới khoảng 2 * 10^17 nên phải dùng số nguyên 64 bit.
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
