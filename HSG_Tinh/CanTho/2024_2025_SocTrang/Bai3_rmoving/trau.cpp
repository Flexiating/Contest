// Lời giải trâu: mô phỏng robot trượt từng ô và kiểm tra từng ô mà robot chiếm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<string> kho(m);
    for (string &s : kho) cin >> s;

    vector<pair<int, int>> dau;
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) if (kho[i][j] == 'R') dau.push_back({i, j});
    }

    int dx[] = {-1, 1, 0, 0}, dy[] = {0, 0, -1, 1};

    map<pair<int, int>, int> buoc;    // độ dời so với lúc đầu
    queue<pair<int, int>> h;
    buoc[{0, 0}] = 0;
    h.push({0, 0});

    while (!h.empty()) {
        auto p = h.front();
        h.pop();

        for (int t = 0; t < 4; t++) {
            auto [x, y] = p;

            while (true) {
                bool dam = false, conTrong = false;

                for (auto [i, j] : dau) {
                    int u = i + x + dx[t], v = j + y + dy[t];
                    if (u < 0 || u >= m || v < 0 || v >= n) continue;
                    conTrong = true;
                    dam = dam || kho[u][v] == '#';
                }

                if (!conTrong) {
                    cout << buoc[p] + 1 << endl;
                    return 0;
                }

                if (dam) break;
                x += dx[t], y += dy[t];
            }

            if (!buoc.count({x, y})) buoc[{x, y}] = buoc[p] + 1, h.push({x, y});
        }
    }

    cout << -1 << endl;

    return 0;
}
