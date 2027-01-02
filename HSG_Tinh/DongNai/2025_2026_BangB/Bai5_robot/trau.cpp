// Robot - lời giải trâu O(N^3): f[i][d] là tổng lớn nhất khi tới i bằng bước dài d.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    if (n > 1500) return 1;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;

    vector<vector<long long>> f(n, vector<long long>(n + 1, -4e18));
    f[0][n] = a[0];

    for (int i = 1; i < n; i++)
        for (int d = 1; d <= i; d++)
            for (int t = d; t <= n; t++)
                if (f[i - d][t] > -4e18) f[i][d] = max(f[i][d], f[i - d][t] + a[i]);

    cout << *max_element(f[n - 1].begin(), f[n - 1].end()) << '\n';
}
