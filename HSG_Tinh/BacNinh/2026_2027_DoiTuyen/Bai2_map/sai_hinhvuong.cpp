// Sai: chỉ tìm hình vuông chung lớn nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int m, n, kq = 0;
        cin >> m >> n;
        vector<string> a(m), b(m);
        for (auto &s : a) cin >> s;
        for (auto &s : b) cin >> s;
        for (int dx = 1 - m; dx < m; dx++) for (int dy = 1 - n; dy < n; dy++) {
            vector<unsigned char> f(n + 1), g(n + 1);
            for (int i = 0; i < m; i++) {
                for (int j = 0; j < n; j++) {
                    bool ok = i + dx >= 0 && i + dx < m && j + dy >= 0 && j + dy < n && a[i][j] == b[i + dx][j + dy];
                    g[j + 1] = ok ? min({f[j], f[j + 1], g[j]}) + 1 : 0;
                    kq = max<int>(kq, g[j + 1]);
                }
                swap(f, g);
            }
        }
        cout << kq * kq << '\n';
    }
    return 0;
}
