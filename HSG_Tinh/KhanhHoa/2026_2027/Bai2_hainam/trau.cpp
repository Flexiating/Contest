// Lời giải trâu: lan số hiệu vùng cho tới khi không còn thay đổi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int m, n;
    cin >> m >> n;

    vector<vector<long long>> a(m, vector<long long>(n));
    vector<vector<int>> vung(m, vector<int>(n));

    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            cin >> a[i][j];
            vung[i][j] = i * n + j;
        }
    }

    bool doi = true;

    while (doi) {
        doi = false;

        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++)
                for (int u = max(0, i - 1); u <= min(m - 1, i + 1); u++)
                    for (int v = max(0, j - 1); v <= min(n - 1, j + 1); v++)
                        if (a[i][j] && a[u][v] && vung[u][v] < vung[i][j]) {
                            vung[i][j] = vung[u][v];
                            doi = true;
                        }
    }

    map<int, long long> tong;
    long long dapAn = 0;

    for (int i = 0; i < m; i++)
        for (int j = 0; j < n; j++) dapAn = max(dapAn, tong[vung[i][j]] += a[i][j]);

    cout << dapAn << endl;

    return 0;
}
