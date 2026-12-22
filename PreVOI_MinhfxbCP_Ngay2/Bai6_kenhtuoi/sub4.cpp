// KENHTUOI - Subtask 4 (w_v = 1). Độ phức tạp O(N log^2 N).
// Sau bước đổi biến (xem sub1.cpp), làm slope trick trên cây.
// Hàm g_v(x) = chi phí nhỏ nhất của cây con gốc v khi h'_v <= x: hàm lồi, không tăng, gấp khúc.
// Lưu g_v bằng một heap max các cặp (điểm gãy, độ thay đổi hệ số góc); bên phải mọi điểm gãy thì g_v là hằng số.
// Khi mọi w = 1, mỗi điểm gãy chỉ cần lưu như một số nguyên: thêm hồ v là đẩy a' vào heap HAI lần rồi lấy ra số lớn nhất q,
// chi phí tăng q - a'. Cộng các hàm của các con = gộp heap; luôn đổ heap nhỏ vào heap lớn để mỗi phần tử bị
// chuyển không quá log N lần.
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
    vector<priority_queue<ll>> h(n + 1);
    ll ans = 0;
    for (int v = n; v >= 1; v--) {                // p_v < v: khi tới v thì mọi con của v đã xong
        h[v].push(a[v]); h[v].push(a[v]);
        ans += h[v].top() - a[v];
        h[v].pop();
        if (v == 1) break;
        auto &P = h[p[v]], &Q = h[v];
        if (P.size() < Q.size()) swap(P, Q);
        while (!Q.empty()) { P.push(Q.top()); Q.pop(); }
    }
    cout << ans << "\n";
}
