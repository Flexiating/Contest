// Sai: bỏ qua k, chỉ tìm khu vực có hai loại ô bằng nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int m, n, k;
        cin >> m >> n >> k;
        vector<string> g(m);
        for (auto &s : g) cin >> s;
        if (m > n) {
            vector<string> h(n, string(m, ' '));
            for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) h[j][i] = g[i][j];
            swap(g, h), swap(m, n);
        }

        int kq = 0, L = m * n;
        vector<int> dau(2 * L + 1, -1);
        for (int a = 0; a < m; a++) {
            vector<int> c(n);
            for (int b = a; b < m; b++) {
                vector<int> p(n + 1, L);
                dau[L] = 0;
                for (int j = 1; j <= n; j++) {
                    c[j - 1] += g[b][j - 1] == 'A' ? 1 : -1;
                    p[j] = p[j - 1] + c[j - 1];
                    if (dau[p[j]] < 0) dau[p[j]] = j;
                    kq = max(kq, (j - dau[p[j]]) * (b - a + 1));
                }
                for (int x : p) dau[x] = -1;
            }
        }
        cout << kq << '\n';
    }
    return 0;
}
