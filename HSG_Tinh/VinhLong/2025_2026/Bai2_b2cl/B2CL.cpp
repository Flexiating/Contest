// Chênh lệch - O(N^2)
//
// Tính tổng tiền tố hai chiều. Với mỗi cặp vết cắt (sau hàng i, sau cột j),
// bốn tổng suy ra ngay từ bảng tiền tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<long long>> tong(n + 1, vector<long long>(n + 1, 0));

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= n; j++) {
            long long x;
            cin >> x;

            tong[i][j] = x + tong[i - 1][j] + tong[i][j - 1] - tong[i - 1][j - 1];
        }
    }

    long long dapAn = LLONG_MAX;

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < n; j++) {
            long long trenTrai = tong[i][j];
            long long trenPhai = tong[i][n] - tong[i][j];
            long long duoiTrai = tong[n][j] - tong[i][j];
            long long duoiPhai = tong[n][n] - tong[i][n] - tong[n][j] + tong[i][j];

            long long lonNhat = max({trenTrai, trenPhai, duoiTrai, duoiPhai});
            long long nhoNhat = min({trenTrai, trenPhai, duoiTrai, duoiPhai});

            dapAn = min(dapAn, lonNhat - nhoNhat);
        }
    }

    cout << dapAn << '\n';

    return 0;
}
