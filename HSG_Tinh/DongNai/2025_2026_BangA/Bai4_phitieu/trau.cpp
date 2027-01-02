// Phi tiêu - lời giải trâu O(K * N * M): quy hoạch động lại sau mỗi lần ném.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;

    vector<vector<int>> con(n + 1, vector<int>(m + 1, 1));

    while (k--) {
        int r, c, tot = 0;
        cin >> r >> c;
        con[r][c] = 0;

        vector<vector<int>> f(n + 1, vector<int>(m + 1, 0));

        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= m; j++) {
                if (con[i][j]) f[i][j] = 1 + min({f[i - 1][j], f[i][j - 1], f[i - 1][j - 1]});
                tot = max(tot, f[i][j]);
            }
        }

        cout << tot << '\n';
    }
}
