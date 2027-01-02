// Sàn thi đấu - mảng hiệu hai chiều và quy hoạch động, O(mn + k)
//
// Bước 1: dùng mảng hiệu hai chiều để tính độ cao cuối cùng của mọi ô.
//
// Bước 2: canh[i][j] là cạnh của hình vuông phẳng lớn nhất có góc dưới phải là ô (i, j).
// Nếu bốn ô (i, j), (i-1, j), (i, j-1), (i-1, j-1) cao bằng nhau thì
//   canh[i][j] = 1 + min(canh[i-1][j], canh[i][j-1], canh[i-1][j-1]),
// ngược lại canh[i][j] = 1.

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 2005;

int cao[MAXN][MAXN];
int canh[MAXN][MAXN];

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
            canh[i][j] = 1;

            bool bangNhau = i > 1 && j > 1
                            && cao[i][j] == cao[i - 1][j]
                            && cao[i][j] == cao[i][j - 1]
                            && cao[i][j] == cao[i - 1][j - 1];

            if (bangNhau) {
                canh[i][j] += min({canh[i - 1][j], canh[i][j - 1], canh[i - 1][j - 1]});
            }

            dapAn = max(dapAn, canh[i][j]);
        }
    }

    cout << dapAn << endl;

    return 0;
}
