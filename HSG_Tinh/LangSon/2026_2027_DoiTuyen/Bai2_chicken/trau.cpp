// Trâu: con gà không an toàn khi có một đường thẳng qua hai con chó để mọi con chó ở một phía, con gà ở hẳn phía kia.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n;
    vector<__int128> x(n), y(n);
    for (int i = 0; i < n; i++) {
        long long a, b;
        cin >> a >> b;
        x[i] = a, y[i] = b;
    }

    vector<array<int, 2>> bien;
    for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
        if (i == j) continue;
        bool ok = true, thang = true;
        for (int t = 0; t < n && ok; t++) {
            __int128 c = (x[j] - x[i]) * (y[t] - y[i]) - (y[j] - y[i]) * (x[t] - x[i]);
            ok = c >= 0;
            thang &= c == 0;
        }
        if (ok && !thang) bien.push_back({i, j});
    }

    cin >> k;
    int dem = 0;
    while (k--) {
        long long a, b;
        cin >> a >> b;
        bool ok = !bien.empty();
        for (auto [i, j] : bien) ok &= (x[j] - x[i]) * (b - y[i]) - (y[j] - y[i]) * (a - x[i]) >= 0;
        dem += ok;
    }
    cout << dem << '\n';
    return 0;
}
