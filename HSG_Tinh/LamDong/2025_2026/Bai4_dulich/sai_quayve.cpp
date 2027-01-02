// Sai: bắt hành trình phải quay về điểm xuất phát.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto &h : c) for (auto &x : h) cin >> x;

    vector<vector<long long>> f(1 << n, vector<long long>(n, 1e18));
    f[1][0] = 0;

    for (int t = 1; t < (1 << n); t++)
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                if (!(t >> j & 1)) f[t | 1 << j][j] = min(f[t | 1 << j][j], f[t][i] + c[i][j]);

    long long dapAn = 1e18;
    for (int i = 1; i < n; i++) dapAn = min(dapAn, f.back()[i] + c[i][0]);

    cout << dapAn << endl;

    return 0;
}
