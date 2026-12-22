// KENHTUOI - Subtask 2 (N <= 2000). Độ phức tạp O(N^2).
// Sau bước đổi biến (xem sub1.cpp), chỉ cần xét h'_v thuộc tập các giá trị a' đã sắp xếp x_1 < x_2 < ... < x_m.
// f[v][j] = chi phí nhỏ nhất của cây con gốc v khi h'_v = x_j
//         = w_v * |x_j - a'_v| + tổng theo con c của min(f[c][1..j]).
// Lưu luôn mảng min tiền tố; vì p_v < v nên duyệt v giảm dần và cộng dồn vào cha.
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
    vector<ll> x(a.begin() + 1, a.end());
    sort(x.begin(), x.end()); x.erase(unique(x.begin(), x.end()), x.end());
    int m = x.size();
    vector<vector<ll>> f(n + 1, vector<ll>(m, 0));
    for (int v = n; v >= 1; v--) {
        for (int j = 0; j < m; j++) {
            f[v][j] += w[v] * llabs(x[j] - a[v]);
            if (j) f[v][j] = min(f[v][j], f[v][j - 1]);
        }
        if (v > 1) for (int j = 0; j < m; j++) f[p[v]][j] += f[v][j];
    }
    cout << f[1][m - 1] << "\n";
}
