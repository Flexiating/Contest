// Lời giải trâu: bài toán cái túi hai chiều, O(M * A * B).

#include <bits/stdc++.h>
using namespace std;

int main() {
    const int MOD = 1'000'000'007;

    int m, A, B;
    cin >> m >> A >> B;

    if (1LL * A * B > 400'000'000LL) return 1;    // quá lớn, không đủ bộ nhớ

    vector<vector<int>> f(A + 1, vector<int>(B + 1, 0));
    f[0][0] = 1;

    while (m--) {
        int a, b;
        cin >> a >> b;

        for (int p = a; p <= A; p++) {
            for (int q = b; q <= B; q++) f[p][q] = (f[p][q] + f[p - a][q - b]) % MOD;
        }
    }

    cout << f[A][B] << endl;

    return 0;
}
