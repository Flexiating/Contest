// Sai: dùng hai con trỏ, thu hẹp từ bên trái mỗi khi chênh lệch vượt quá k.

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

        int kq = 0;
        for (int a = 0; a < m; a++) {
            vector<int> c(n);
            for (int b = a; b < m; b++) {
                int tong = 0;
                for (int i = 0, j = 0; j < n; j++) {
                    tong += c[j] += g[b][j] == 'A' ? 1 : -1;
                    while (abs(tong) > k) tong -= c[i++];
                    kq = max(kq, (j - i + 1) * (b - a + 1));
                }
            }
        }
        cout << kq << '\n';
    }
    return 0;
}
