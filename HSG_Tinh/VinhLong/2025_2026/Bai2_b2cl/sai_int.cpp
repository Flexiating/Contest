// SAI: dùng int cho tổng nên bị tràn số.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<unsigned>> t(n + 1, vector<unsigned>(n + 1));
    for (int i = 1; i <= n; i++) for (int j = 1, x; j <= n; j++) {
        cin >> x;
        t[i][j] = x + t[i - 1][j] + t[i][j - 1] - t[i - 1][j - 1];
    }
    int kq = INT_MAX;
    for (int i = 1; i < n; i++) for (int j = 1; j < n; j++) {
        int a = t[i][j], b = t[i][n] - t[i][j], c = t[n][j] - t[i][j], d = t[n][n] - t[i][n] - t[n][j] + t[i][j];
        kq = min(kq, int((unsigned) max({a, b, c, d}) - (unsigned) min({a, b, c, d})));
    }
    cout << kq << '\n';
}
