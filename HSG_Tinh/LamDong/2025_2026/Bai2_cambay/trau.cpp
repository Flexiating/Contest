// Trâu: với mỗi ô, xem lại cả hàng và cả cột của nó, O(NM (N + M))

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> a(n, vector<int>(m));
    int lon = INT_MIN, nho = INT_MAX;

    for (auto &h : a) {
        for (int &x : h) {
            cin >> x;
            lon = max(lon, x);
            nho = min(nho, x);
        }
    }

    int dapAn = 0;

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            int bay = 0;

            for (int t = 0; t < m; t++) bay += a[i][t] == lon || a[i][t] == nho;
            for (int t = 0; t < n; t++) bay += a[t][j] == lon || a[t][j] == nho;

            if (bay == 0) dapAn++;
        }
    }

    cout << dapAn << endl;

    return 0;
}
