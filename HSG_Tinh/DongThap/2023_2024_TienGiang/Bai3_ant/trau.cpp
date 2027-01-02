// Lời giải trâu: thử mọi đường đi không lặp ô bằng quay lui.

#include <bits/stdc++.h>
using namespace std;

int n, m, itNhat = INT_MAX, soCach = 0;
vector<string> bang;

void di(int x, int y, int buoc) {
    if (x < 0 || x >= n || y < 0 || y >= m || bang[x][y] == '0') return;
    if (buoc > itNhat) return;

    if (x == n - 1 && y == m - 1) {
        if (buoc < itNhat) itNhat = buoc, soCach = 0;
        soCach++;
        return;
    }

    bang[x][y] = '0';

    di(x + 1, y, buoc + 1);
    di(x - 1, y, buoc + 1);
    di(x, y + 1, buoc + 1);
    di(x, y - 1, buoc + 1);

    bang[x][y] = '1';
}

int main() {
    cin >> n >> m;

    bang.resize(n);
    for (string &dong : bang) cin >> dong;

    di(0, 0, 0);

    cout << soCach % 100'000'007 << '\n' << itNhat << endl;

    return 0;
}
