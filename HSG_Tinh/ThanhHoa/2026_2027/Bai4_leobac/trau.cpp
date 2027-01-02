// Lời giải trâu: thử mọi cách leo.

#include <bits/stdc++.h>
using namespace std;

int n, k, m, toiDa;
vector<bool> hong;

long long thu(int i, int daDung, bool vuaDai) {
    if (i == n) return 1;

    long long dem = 0;

    for (int b = 1; b <= k && i + b <= n; b++) {
        if (hong[i + b]) continue;
        if (b >= 2 && (vuaDai || daDung == toiDa)) continue;

        dem += thu(i + b, daDung + (b >= 2), b >= 2);
    }

    return dem;
}

int main() {
    cin >> n >> k >> m >> toiDa;

    hong.assign(n + 1, false);

    for (int i = 0; i < m; i++) {
        int b;
        cin >> b;
        hong[b] = true;
    }

    cout << thu(0, 0, false) % 1000000007 << endl;

    return 0;
}
