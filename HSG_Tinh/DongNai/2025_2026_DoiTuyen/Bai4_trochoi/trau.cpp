// Lời giải trâu: thử cả ba cách làm trong mỗi ngày.

#include <bits/stdc++.h>
using namespace std;

int n, m, c, totNhat = 0;
int x[20];

void choi(int ngay, int keo, int gio, bool homQuaLay) {
    if (ngay == n) {
        if (gio == 0) totNhat = max(totNhat, keo);
        return;
    }

    choi(ngay + 1, keo, gio, false);

    if (gio > 0 && keo >= c) choi(ngay + 1, keo - c, gio - 1, false);

    if (gio == 0 || (homQuaLay && gio < m)) choi(ngay + 1, keo + x[ngay], gio + 1, true);
}

int main() {
    cin >> n >> m >> c;

    if (n > 15) return 1;
    for (int i = 0; i < n; i++) cin >> x[i];

    choi(0, 0, 0, false);

    cout << totNhat << endl;

    return 0;
}
