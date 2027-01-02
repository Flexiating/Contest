// FARM - lời giải trâu O(N^3): f[i][j] là số đoạn nhiều nhất khi đoạn cuối là j + 1..i.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> p(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> p[i], p[i] += p[i - 1];
    if (n > 2500) for (;;) ;

    vector<vector<int>> f(n + 1, vector<int>(n + 1, -1));
    int kq = 0;

    for (int i = 1; i <= n; i++)
        for (int j = 0; j < i; j++) {
            int s = p[i] - p[j];
            if (s <= 0) continue;
            if (j == 0) f[i][j] = 1;
            for (int k = 0; k < j; k++) if (f[j][k] > 0 && p[j] - p[k] <= s) f[i][j] = max(f[i][j], f[j][k] + 1);
            if (i == n) kq = max(kq, f[i][j]);
        }

    cout << kq << '\n';
}
