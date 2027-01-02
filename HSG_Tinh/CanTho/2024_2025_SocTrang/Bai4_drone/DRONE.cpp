// Điều khiển drone trong nhà kho ba chiều - tìm kiếm theo chiều rộng, O(X * Y * Z)

#include <bits/stdc++.h>
using namespace std;

const int HUONG[6][3] = {{1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int X, Y, Z;
    cin >> X >> Y >> Z;

    int xs, ys, zs, xd, yd, zd;
    cin >> xs >> ys >> zs >> xd >> yd >> zd;

    vector<string> kho(X * Y);    // dòng x * Y + y ứng với cặp (x, y)
    for (string &dong : kho) cin >> dong;

    // Đánh số ô (x, y, z) là (x * Y + y) * Z + z để dùng mảng một chiều.
    auto soHieu = [&](int x, int y, int z) { return (x * Y + y) * Z + z; };

    vector<int> buoc(X * Y * Z, -1);
    vector<array<int, 3>> hangDoi = {{xs, ys, zs}};
    buoc[soHieu(xs, ys, zs)] = 0;

    for (size_t dau = 0; dau < hangDoi.size(); dau++) {
        auto [x, y, z] = hangDoi[dau];

        for (auto &h : HUONG) {
            int u = x + h[0], v = y + h[1], t = z + h[2];

            if (u < 0 || u >= X || v < 0 || v >= Y || t < 0 || t >= Z) continue;
            if (kho[u * Y + v][t] == '1' || buoc[soHieu(u, v, t)] != -1) continue;

            buoc[soHieu(u, v, t)] = buoc[soHieu(x, y, z)] + 1;
            hangDoi.push_back({u, v, t});
        }
    }

    cout << buoc[soHieu(xd, yd, zd)] << endl;

    return 0;
}
