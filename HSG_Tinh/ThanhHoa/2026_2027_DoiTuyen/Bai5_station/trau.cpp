// Trâu: thử mọi nhóm cuối và mọi vị trí đặt trạm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, K;
    cin >> n >> K;

    vector<long long> x(n + 1), w(n + 1), c(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i];
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 1; i <= n; i++) cin >> c[i];

    const long long VO_CUNG = 4e18;

    // phi[l][r]: chi phí nhỏ nhất của nhóm l..r
    vector<vector<long long>> phi(n + 2, vector<long long>(n + 2, VO_CUNG));

    for (int j = 1; j <= n; j++) {
        long long trai = 0;

        for (int l = j; l >= 1; l--) {
            trai += w[l] * (x[j] - x[l]);
            long long phai = 0;

            for (int r = j; r <= n; r++) {
                phai += w[r] * (x[r] - x[j]);
                phi[l][r] = min(phi[l][r], c[j] + trai + phai);
            }
        }
    }

    vector<long long> f(n + 1, VO_CUNG);
    f[0] = 0;

    for (int k = 1; k <= K; k++) {
        vector<long long> g(n + 1, VO_CUNG);

        for (int r = 1; r <= n; r++) {
            for (int l = 1; l <= r; l++) {
                if (f[l - 1] < VO_CUNG) g[r] = min(g[r], f[l - 1] + phi[l][r]);
            }
        }

        f = g;
    }

    cout << f[n] << endl;

    return 0;
}
