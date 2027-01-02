// SAI: chỉ cho kiến đi xuống và sang phải.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;

    vector<vector<int>> f(n + 1, vector<int>(m + 1, 0));

    for (int i = 1; i <= n; i++) {
        string dong;
        cin >> dong;

        for (int j = 1; j <= m; j++) {
            if (dong[j - 1] == '0') continue;
            f[i][j] = (i + j == 2 ? 1 : (f[i - 1][j] + f[i][j - 1]) % 100'000'007);
        }
    }

    cout << f[n][m] << '\n' << n + m - 2 << endl;

    return 0;
}
