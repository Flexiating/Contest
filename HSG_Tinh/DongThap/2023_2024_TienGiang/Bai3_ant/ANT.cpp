// Con kiến - tìm kiếm theo chiều rộng, O(n * m)
//
// buoc[x][y] là số bước ít nhất để tới ô (x, y), soCach[x][y] là số đường đi ngắn
// nhất tới ô đó. Khi đi từ ô u sang ô kề v:
//   - v chưa tới: buoc[v] = buoc[u] + 1, soCach[v] = soCach[u];
//   - v đã tới với đúng buoc[u] + 1 bước: cộng thêm soCach[u].

#include <bits/stdc++.h>
using namespace std;

const int MOD = 100'000'007;
const int DX[4] = {1, -1, 0, 0};
const int DY[4] = {0, 0, 1, -1};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<string> bang(n);
    for (string &dong : bang) cin >> dong;

    vector<vector<int>> buoc(n, vector<int>(m, -1));
    vector<vector<int>> soCach(n, vector<int>(m, 0));
    queue<pair<int, int>> hangDoi;

    buoc[0][0] = 0;
    soCach[0][0] = 1;
    hangDoi.push({0, 0});

    while (!hangDoi.empty()) {
        auto [x, y] = hangDoi.front();
        hangDoi.pop();

        for (int huong = 0; huong < 4; huong++) {
            int u = x + DX[huong], v = y + DY[huong];

            if (u < 0 || u >= n || v < 0 || v >= m || bang[u][v] == '0') continue;

            if (buoc[u][v] == -1) {
                buoc[u][v] = buoc[x][y] + 1;
                hangDoi.push({u, v});
            }

            if (buoc[u][v] == buoc[x][y] + 1) {
                soCach[u][v] = (soCach[u][v] + soCach[x][y]) % MOD;
            }
        }
    }

    cout << soCach[n - 1][m - 1] << '\n' << buoc[n - 1][m - 1] << endl;

    return 0;
}
