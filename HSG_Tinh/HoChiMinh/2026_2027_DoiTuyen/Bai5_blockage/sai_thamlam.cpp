// SAI: tham lam, chọn ô tốt nhất thứ nhất rồi mới chọn ô tốt nhất thứ hai.

#include <bits/stdc++.h>
using namespace std;

int n, m, k;
long long a[305][305], f[305][305], g[305][305];

int main() {
    cin >> n >> m;
    for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) cin >> a[i][j];
    cin >> k;
    vector<pair<int, int>> c(k);
    for (auto &[x, y] : c) cin >> x >> y;

    long long kq = -1;

    for (int lan = 0; lan < 2; lan++) {
        memset(f, -1, sizeof f), memset(g, -1, sizeof g);
        for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) {
            long long t = i + j == 2 ? 0 : max(i > 1 ? f[i - 1][j] : -1, j > 1 ? f[i][j - 1] : -1);
            if (a[i][j] != -1 && t >= 0) f[i][j] = t + a[i][j];
        }
        for (int i = n; i; i--) for (int j = m; j; j--) {
            long long t = i == n && j == m ? 0 : max(i < n ? g[i + 1][j] : -1, j < m ? g[i][j + 1] : -1);
            if (a[i][j] != -1 && t >= 0) g[i][j] = t + a[i][j];
        }

        vector<multiset<long long>> s(n + m + 1);
        auto q = [&](int i, int j) { return f[i][j] < 0 || g[i][j] < 0 ? -1LL : f[i][j] + g[i][j] - a[i][j]; };
        for (int i = 1; i <= n; i++) for (int j = 1; j <= m; j++) s[i + j].insert(q(i, j));

        long long tot = 4e18;
        pair<int, int> chon;
        for (auto [x, y] : c) {
            if (a[x][y] == -1) continue;
            auto it = s[x + y].rbegin();
            long long v = *it == q(x, y) && s[x + y].size() > 1 ? *next(it) : *it;
            if (v < tot) tot = v, chon = {x, y};
        }
        a[chon.first][chon.second] = -1;
        kq = tot;
    }
    cout << kq << '\n';
}
