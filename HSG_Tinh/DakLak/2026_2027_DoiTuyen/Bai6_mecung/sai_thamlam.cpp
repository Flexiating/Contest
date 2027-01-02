// Sai: luôn bước sang ô kề có phần thưởng lớn nhất chưa đi qua.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n * n);
    for (int &x : a) cin >> x;

    while (q--) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;
        x--, y--, u--, v--;

        int kq = a[x * n + y];

        // Chỉ đi về phía đích, mỗi bước chọn ô lớn hơn.
        while (x != u || y != v) {
            int dx = (u > x) - (u < x), dy = (v > y) - (v < y);

            if (dy == 0 || (dx != 0 && a[(x + dx) * n + y] >= a[x * n + y + dy]))
                x += dx;
            else
                y += dy;

            kq = min(kq, a[x * n + y]);
        }

        cout << kq << '\n';
    }

    return 0;
}
