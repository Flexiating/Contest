// Lời giải trâu: với mỗi hình chữ nhật, kiểm tra từng điểm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<pair<int, int>> diem(n);
    for (auto &[x, y] : diem) cin >> x >> y;

    while (q--) {
        int x1, y1, x2, y2, dem = 0;
        cin >> x1 >> y1 >> x2 >> y2;

        for (auto [x, y] : diem) {
            if (x < x1 || x > x2 || y < y1 || y > y2) continue;
            if (x == x1 || x == x2 || y == y1 || y == y2) dem++;
        }

        cout << dem << '\n';
    }

    return 0;
}
