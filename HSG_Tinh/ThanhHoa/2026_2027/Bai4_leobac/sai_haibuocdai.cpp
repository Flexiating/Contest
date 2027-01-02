// Sai: cho phép hai bước dài liền nhau.

#include <bits/stdc++.h>
using namespace std;

const int MOD = 1000000007;

int main() {
    int n, k, m, toiDa;
    cin >> n >> k >> m >> toiDa;

    vector<bool> hong(n + 1, false);

    for (int i = 0; i < m; i++) {
        int b;
        cin >> b;
        hong[b] = true;
    }

    vector<int> don(n + 2, 0);
    long long dapAn = 0;

    for (int buoc = 0; buoc <= toiDa; buoc++) {
        vector<int> f(n + 1, 0);
        if (buoc == 0) f[0] = 1;

        for (int i = 1; i <= n; i++) {
            if (hong[i]) continue;

            f[i] = f[i - 1];

            int dau = max(0, i - k), cuoi = i - 2;
            if (dau <= cuoi) f[i] = (f[i] + 0LL + don[cuoi + 1] - don[dau] + MOD) % MOD;
        }

        dapAn += f[n];
        for (int i = 0; i <= n; i++) don[i + 1] = (don[i] + f[i]) % MOD;
    }

    cout << dapAn % MOD << endl;

    return 0;
}
