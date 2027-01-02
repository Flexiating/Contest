// Lời giải trâu: tìm ước bằng cách thử tới căn bậc hai, rồi thử mọi đoạn con.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long m;
    cin >> n >> m;

    vector<long long> f(n, 0);

    for (long long &tong : f) {
        int x;
        cin >> x;

        for (int d = 1; 1LL * d * d <= x; d++) {
            if (x % d != 0) continue;

            tong += d;
            if (d != x / d) tong += x / d;
        }

        tong -= x;
    }

    int dapAn = 0;

    for (int i = 0; i < n; i++) {
        long long nho = f[i], lon = f[i];

        for (int j = i; j < n; j++) {
            nho = min(nho, f[j]);
            lon = max(lon, f[j]);

            if (lon - nho > m) break;

            dapAn = max(dapAn, j - i + 1);
        }
    }

    cout << dapAn << endl;

    return 0;
}
