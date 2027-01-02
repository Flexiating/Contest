// Trâu: tăng từng ô rồi thử mọi hình vuông.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n, k;
    cin >> m >> n >> k;

    vector<vector<int>> cao(m + 1, vector<int>(n + 1, 0));

    while (k--) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;

        for (int i = x; i <= u; i++) {
            for (int j = y; j <= v; j++) cao[i][j]++;
        }
    }

    int dapAn = 0;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            for (int c = 1; i + c - 1 <= m && j + c - 1 <= n; c++) {
                bool phang = true;

                for (int t = 0; t < c && phang; t++) {
                    if (cao[i + c - 1][j + t] != cao[i][j]) phang = false;
                    if (cao[i + t][j + c - 1] != cao[i][j]) phang = false;
                }

                if (!phang) break;
                dapAn = max(dapAn, c);
            }
        }
    }

    cout << dapAn << endl;

    return 0;
}
