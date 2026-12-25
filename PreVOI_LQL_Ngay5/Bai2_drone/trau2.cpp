// O(N^2 * M): cố định hàng trên và hàng dưới, tìm dãy cột toàn 0 dài nhất; hệ số tổ hợp bằng tam giác Pascal.
#include <bits/stdc++.h>
using namespace std;
int main() {
    int n, m; cin >> n >> m; vector<string> s(n); for (auto &x : s) cin >> x;
    const int P = 998244353; vector<int> w(n + 1, 0);
    for (int a = 0; a < n; a++) { vector<char> ok(m, 1);
        for (int b = a; b < n; b++) { int run = 0; for (int j = 0; j < m; j++) { ok[j] &= s[b][j] == '0'; run = ok[j] ? run + 1 : 0; w[b - a + 1] = max(w[b - a + 1], run); } } }
    // ways[x][y] = số chuỗi x lệnh dọc, y lệnh ngang = 2*(ways[x-1][y] + ways[x][y-1])
    vector<int> way(m, 0); long long ans = 0;
    for (int x = 0; x < n; x++) for (int y = 0; y < m; y++) {
        if (!x && !y) way[y] = 1; else way[y] = 2LL * ((x ? way[y] : 0) + (y ? way[y - 1] : 0)) % P;
        if (x + y && y < w[x + 1]) ans += way[y]; }
    cout << ans % P << '\n';
}
