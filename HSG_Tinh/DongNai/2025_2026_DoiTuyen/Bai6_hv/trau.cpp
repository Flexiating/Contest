// Lời giải trâu: với mỗi cạnh k, thử mọi vị trí nguyên của hai hình vuông. Chỉ dùng khi
// toạ độ nhỏ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int c, q;
    cin >> c >> q;

    while (c--) {
        int n;
        cin >> n;

        vector<pair<int, int>> p(n);
        int nho = INT_MAX, lon = INT_MIN;

        for (auto &[x, y] : p) {
            cin >> x >> y;
            nho = min({nho, x, y});
            lon = max({lon, x, y});
        }

        if (1LL * lon - nho > 12 || n > 60) return 1;

        for (int k = 0;; k++) {
            // Mỗi vị trí góc dưới trái đi cùng tập điểm mà hình vuông phủ được.
            vector<tuple<int, int, long long>> viTri;

            for (int x = nho - k - 1; x <= lon + 1; x++) {
                for (int y = nho - k - 1; y <= lon + 1; y++) {
                    long long phu = 0;
                    for (int i = 0; i < n; i++) {
                        auto [u, v] = p[i];
                        if (x <= u && u <= x + k && y <= v && v <= y + k) phu |= 1LL << i;
                    }
                    viTri.push_back({x, y, phu});
                }
            }

            long long tatCa = (1LL << n) - 1;
            bool duoc = false;

            for (auto [x, y, a] : viTri) {
                if (duoc || a == 0) continue;
                for (auto [u, v, b] : viTri) {
                    if ((a | b) != tatCa) continue;
                    if (q == 1 || abs(x - u) > k || abs(y - v) > k) duoc = true;
                }
            }

            if (duoc) {
                cout << k << '\n';
                break;
            }
        }
    }

    return 0;
}
