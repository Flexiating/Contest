// Chậm: cộng từng bước dài, O(n * k * L).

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

    vector<int> truoc(n + 1, 0);
    long long dapAn = 0;

    for (int buoc = 0; buoc <= toiDa; buoc++) {
        vector<int> ngan(n + 1, 0), dai(n + 1, 0);
        if (buoc == 0) ngan[0] = 1;

        for (int i = 1; i <= n; i++) {
            if (hong[i]) continue;

            ngan[i] = (ngan[i - 1] + dai[i - 1]) % MOD;
            for (int j = max(0, i - k); j <= i - 2; j++) dai[i] = (dai[i] + truoc[j]) % MOD;
        }

        dapAn += ngan[n] + dai[n];
        truoc = ngan;
    }

    cout << dapAn % MOD << endl;

    return 0;
}
