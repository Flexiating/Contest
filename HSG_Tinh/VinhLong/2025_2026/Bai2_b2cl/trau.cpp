// Chênh lệch - lời giải trâu O(N^4): cộng lại cả bảng cho mỗi cách cắt.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<vector<long long>> a(n, vector<long long>(n));
    for (auto &h : a) for (auto &x : h) cin >> x;

    long long kq = 4e18;

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < n; j++) {
            long long t[4] = {0, 0, 0, 0};

            for (int x = 0; x < n; x++)
                for (int y = 0; y < n; y++) t[(x >= i) * 2 + (y >= j)] += a[x][y];

            kq = min(kq, *max_element(t, t + 4) - *min_element(t, t + 4));
        }
    }

    cout << kq << '\n';
}
