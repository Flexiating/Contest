// Chậm: không xoay bảng, luôn thử mọi cặp hàng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int m, n, k;
        cin >> m >> n >> k;
        vector<string> g(m);
        for (auto &s : g) cin >> s;

        int kq = 0, L = m * n + k;
        vector<int> dau(2 * L + 1, 1e9);
        for (int a = 0; a < m; a++) {
            vector<int> c(n), p(n + 1, L);
            for (int b = a; b < m; b++) {
                dau[L] = 0;
                for (int j = 1; j <= n; j++) {
                    c[j - 1] += g[b][j - 1] == 'A' ? 1 : -1;
                    p[j] = p[j - 1] + c[j - 1];
                    dau[p[j]] = min(dau[p[j]], j);
                    int i = *min_element(dau.begin() + p[j] - k, dau.begin() + p[j] + k + 1);
                    kq = max(kq, (j - i) * (b - a + 1));
                }
                for (int x : p) dau[x] = 1e9;
            }
        }
        cout << kq << '\n';
    }
    return 0;
}
