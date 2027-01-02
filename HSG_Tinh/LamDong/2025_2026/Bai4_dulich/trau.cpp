// Trâu: thử mọi thứ tự ghé thăm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto &h : c) for (auto &x : h) cin >> x;

    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long dapAn = LLONG_MAX;

    do {
        long long tong = 0;
        for (int i = 0; i + 1 < n; i++) tong += c[p[i]][p[i + 1]];
        dapAn = min(dapAn, tong);
    } while (next_permutation(p.begin(), p.end()));

    cout << dapAn << endl;

    return 0;
}
