// KENHTUOI - Subtask 3 (p_v = v - 1). Độ phức tạp O(N log N).
// Sau bước đổi biến (xem sub1.cpp) ta cần dãy h'_N <= h'_{N-1} <= ... <= h'_1: slope trick trên một dãy.
// Hàm g_v(x) = chi phí nhỏ nhất của cây con gốc v khi h'_v <= x: hàm lồi, không tăng, gấp khúc.
// Lưu g_v bằng một heap max các cặp (điểm gãy, độ thay đổi hệ số góc); bên phải mọi điểm gãy thì g_v là hằng số.
// Thêm hồ v: cộng w|x - a'| tạo điểm gãy (a', 2w), hệ số góc ngoài cùng bên phải thành +w. Phần đi lên phải bị san phẳng:
// lấy các điểm gãy lớn nhất ra cho tới khi đủ tổng trọng số w. Mỗi phần trọng số c lấy ra tại điểm q góp c*q vào chi phí;
// chi phí nhỏ nhất tăng thêm (tổng c*q) - w*a'.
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
    priority_queue<pair<ll, ll>> h;
    ll ans = 0;
    for (int v = n; v >= 1; v--) {
        h.push({a[v], 2 * w[v]});
        ans -= w[v] * a[v];
        for (ll need = w[v]; need > 0; ) {
            auto [q, c] = h.top(); h.pop();
            ll t = min(c, need);
            ans += t * q; need -= t;
            if (c > t) h.push({q, c - t});
        }
    }
    cout << ans << "\n";
}
