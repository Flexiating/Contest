// Sai: cho phép bỏ trống một đoạn (coi đoạn có tổng âm là 0).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> p(n + 1, 0), truoc(n + 1, 0);
    vector<long long> nho(3, LLONG_MAX / 4), nhoHai(3, LLONG_MAX / 4);
    long long dapAn = 0;

    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        p[i] += p[i - 1];
    }

    for (int i = 3; i <= n; i++) {
        nho[i % 3] = min(nho[i % 3], p[i - 3]);
        nhoHai[i % 3] = min(nhoHai[i % 3], p[i - 3] - truoc[i - 3]);
        truoc[i] = max(truoc[i - 1], p[i] - nho[i % 3]);
        dapAn = max(dapAn, p[i] - nhoHai[i % 3]);
    }

    cout << dapAn << endl;

    return 0;
}
