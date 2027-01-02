// Đèn lưới - lời giải trâu O(Q * M * N).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n, q;
    cin >> m >> n >> q;
    vector<vector<int>> a(m + 1, vector<int>(n + 1, 0));

    while (q--) {
        int x, y, u, v;
        cin >> x >> y >> u >> v;
        for (int i = x; i <= u; i++) for (int j = y; j <= v; j++) a[i][j] ^= 1;
    }

    int s = 0;
    for (auto &h : a) for (int x : h) s += x;
    cout << s << '\n';
}
