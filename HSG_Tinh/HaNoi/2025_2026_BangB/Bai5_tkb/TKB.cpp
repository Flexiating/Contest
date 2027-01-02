// Tìm kho báu - O(M * N)
//
// Mỗi ô đất là một đỉnh. Đi bộ sang ô đất kề tốn 0, nhảy qua biển tới ô đất
// đầu tiên trên một hướng tốn 1. Tìm đường đi ngắn nhất bằng BFS 0-1.
//
// Với mỗi hướng, tính trước ô đất đầu tiên gặp được từ mỗi ô.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    cin >> m >> n;

    vector<string> bang(m);
    for (auto &hang : bang) cin >> hang;

    auto so = [&](int i, int j) { return i * n + j; };
    auto laDat = [&](int i, int j) { return bang[i][j] != '1'; };

    // den[h][o]: ô đất đầu tiên từ ô o theo hướng h, hoặc -1
    vector<int> den[4];
    for (auto &v : den) v.assign(m * n, -1);

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (i > 0) den[0][so(i, j)] = laDat(i - 1, j) ? so(i - 1, j) : den[0][so(i - 1, j)];
            if (j > 0) den[1][so(i, j)] = laDat(i, j - 1) ? so(i, j - 1) : den[1][so(i, j - 1)];
        }
    }

    for (int i = m - 1; i >= 0; i--) {
        for (int j = n - 1; j >= 0; j--) {
            if (i + 1 < m) den[2][so(i, j)] = laDat(i + 1, j) ? so(i + 1, j) : den[2][so(i + 1, j)];
            if (j + 1 < n) den[3][so(i, j)] = laDat(i, j + 1) ? so(i, j + 1) : den[3][so(i, j + 1)];
        }
    }

    int batDau = 0, khoBau = 0;

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            if (bang[i][j] == '@') batDau = so(i, j);
            if (bang[i][j] == '#') khoBau = so(i, j);
        }
    }

    vector<int> nhay(m * n, INT_MAX);
    deque<int> hang = {batDau};
    nhay[batDau] = 0;

    while (!hang.empty()) {
        int o = hang.front();
        hang.pop_front();

        for (int h = 0; h < 4; h++) {
            int toi = den[h][o];

            if (toi == -1) continue;

            bool canhNhau = (abs(toi - o) == 1 || abs(toi - o) == n) && abs(toi / n - o / n) + abs(toi % n - o % n) == 1;
            int chiPhi = nhay[o] + (canhNhau ? 0 : 1);

            if (chiPhi < nhay[toi]) {
                nhay[toi] = chiPhi;

                if (canhNhau) hang.push_front(toi);
                else          hang.push_back(toi);
            }
        }
    }

    cout << nhay[khoBau] << '\n';

    return 0;
}
