// Trâu: thử mọi cặp góc trên bên trái của hai hình rồi mở rộng dần xuống dưới.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int m, n;
        cin >> m >> n;
        vector<string> a(m), b(m);
        for (auto &s : a) cin >> s;
        for (auto &s : b) cin >> s;

        int kq = 0;
        for (int x = 0; x < m; x++) for (int y = 0; y < n; y++) {
            for (int z = 0; z < m; z++) for (int w = 0; w < n; w++) {
                int rong = n;
                for (int i = 0; max(x, z) + i < m && rong; i++) {
                    int j = 0;
                    while (j < rong && max(y, w) + j < n && a[x + i][y + j] == b[z + i][w + j]) j++;
                    rong = j;
                    kq = max(kq, (i + 1) * rong);
                }
            }
        }
        cout << kq << '\n';
    }
    return 0;
}
