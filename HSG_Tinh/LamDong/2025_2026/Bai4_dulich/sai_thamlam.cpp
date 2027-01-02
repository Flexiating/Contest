// Sai: từ mỗi điểm luôn đi tới điểm chưa ghé có chi phí nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<vector<long long>> c(n, vector<long long>(n));
    for (auto &h : c) for (auto &x : h) cin >> x;

    long long dapAn = LLONG_MAX;

    for (int s = 0; s < n; s++) {
        vector<bool> tham(n, false);
        tham[s] = true;
        long long tong = 0;
        int u = s;

        for (int b = 1; b < n; b++) {
            int v = -1;
            for (int j = 0; j < n; j++) if (!tham[j] && (v < 0 || c[u][j] < c[u][v])) v = j;
            tong += c[u][v];
            tham[v] = true;
            u = v;
        }

        dapAn = min(dapAn, tong);
    }

    cout << dapAn << endl;

    return 0;
}
