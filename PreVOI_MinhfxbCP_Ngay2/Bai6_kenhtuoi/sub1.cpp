// KENHTUOI - Subtask 1 (N <= 7). Độ phức tạp O(N^N * N).
// Bước đổi biến (dùng cho mọi subtask): D(v) = tổng d trên đường từ hồ 1 tới v, đặt a'_v = a_v + D(v), h'_v = h_v + D(v).
// Điều kiện h_p >= h_v + d_v trở thành h'_p >= h'_v, chi phí vẫn là w_v * |h'_v - a'_v|.
// Nhận xét: có phương án tối ưu mà mọi h'_v đều bằng một a' nào đó (nhóm các hồ đang bằng nhau có thể cùng
// nhích lên hoặc xuống mà chi phí không tăng, tới khi chạm một a'). Vậy chỉ cần thử N giá trị cho mỗi hồ.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
int n, p_[10]; ll a_[10], w_[10], h[10], best = LLONG_MAX;
void go(int v, ll cost) {
    if (v > n) { best = min(best, cost); return; }
    for (int i = 1; i <= n; i++) if (v == 1 || a_[i] <= h[p_[v]]) { h[v] = a_[i]; go(v + 1, cost + w_[v] * llabs(h[v] - a_[v])); }
}
int main() {
    ios::sync_with_stdio(false); cin.tie(nullptr);
    if (fopen("kenhtuoi.inp", "r")) { freopen("kenhtuoi.inp", "r", stdin); freopen("kenhtuoi.out", "w", stdout); }
    cin >> n;
    vector<ll> D(n + 1);
    cin >> a_[1] >> w_[1];
    for (int v = 2; v <= n; v++) { ll d; cin >> p_[v] >> d >> a_[v] >> w_[v]; D[v] = D[p_[v]] + d; a_[v] += D[v]; }
    go(1, 0);
    cout << best << "\n";
}
