// Sai: chỉ so hai hình chữ nhật nằm ở cùng một vị trí trong hai bản đồ.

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
        vector<int> h(n);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) h[j] = a[i][j] == b[i][j] ? h[j] + 1 : 0;
            for (int l = 0; l < n; l++) for (int r = l, x = m; r < n; r++) x = min(x, h[r]), kq = max(kq, x * (r - l + 1));
        }
        cout << kq << '\n';
    }
    return 0;
}
