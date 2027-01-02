// Lời giải trâu: thử mọi cặp ô.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n;
    long long s, dapAn = -1;
    cin >> m >> n >> s;

    vector<long long> a(m * n);
    for (long long &x : a) cin >> x;

    for (int i = 0; i < m * n; i++)
        for (int j = i + 1; j < m * n; j++)
            if (a[i] + a[j] <= s) dapAn = max(dapAn, a[i] + a[j]);

    cout << dapAn << endl;

    return 0;
}
