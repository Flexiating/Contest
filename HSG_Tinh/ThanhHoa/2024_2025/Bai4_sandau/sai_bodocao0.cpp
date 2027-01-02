// Sai: bỏ qua các ô chưa được tăng lần nào (độ cao 0).

#include <bits/stdc++.h>
using namespace std;

int cao[2005][2005], canh[2005][2005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n, k;
    cin >> m >> n >> k;

    while (k--) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;

        cao[x][y]++;
        cao[u + 1][y]--;
        cao[x][v + 1]--;
        cao[u + 1][v + 1]++;
    }

    int dapAn = 0;

    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            cao[i][j] += cao[i - 1][j] + cao[i][j - 1] - cao[i - 1][j - 1];
            if (cao[i][j] == 0) continue;

            canh[i][j] = 1;

            if (cao[i][j] == cao[i - 1][j] && cao[i][j] == cao[i][j - 1] && cao[i][j] == cao[i - 1][j - 1]) {
                canh[i][j] += min({canh[i - 1][j], canh[i][j - 1], canh[i - 1][j - 1]});
            }

            dapAn = max(dapAn, canh[i][j]);
        }
    }

    cout << dapAn << endl;

    return 0;
}
