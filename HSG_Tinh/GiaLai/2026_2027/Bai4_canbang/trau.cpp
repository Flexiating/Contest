// Trâu: thử mọi hình chữ nhật con, O(m^2 * n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    cin >> t;

    while (t--) {
        int m, n, k;
        cin >> m >> n >> k;
        vector<vector<int>> s(m + 1, vector<int>(n + 1));
        for (int i = 1; i <= m; i++) {
            string x;
            cin >> x;
            for (int j = 1; j <= n; j++) s[i][j] = s[i - 1][j] + s[i][j - 1] - s[i - 1][j - 1] + (x[j - 1] == 'A' ? 1 : -1);
        }

        int kq = 0;
        for (int a = 0; a < m; a++) for (int b = a + 1; b <= m; b++) {
            for (int c = 0; c < n; c++) for (int d = c + 1; d <= n; d++) {
                if (abs(s[b][d] - s[a][d] - s[b][c] + s[a][c]) <= k) kq = max(kq, (b - a) * (d - c));
            }
        }
        cout << kq << '\n';
    }
    return 0;
}
