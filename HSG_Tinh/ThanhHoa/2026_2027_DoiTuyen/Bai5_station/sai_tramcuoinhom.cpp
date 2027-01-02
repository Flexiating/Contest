// Sai: luôn đặt trạm ở người cuối cùng của nhóm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, K;
    cin >> n >> K;

    vector<long long> x(n + 1), w(n + 1), c(n + 1), W(n + 1, 0), P(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> x[i];
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 1; i <= n; i++) cin >> c[i];

    for (int i = 1; i <= n; i++) {
        W[i] = W[i - 1] + w[i];
        P[i] = P[i - 1] + w[i] * x[i];
    }

    const long long VO_CUNG = 4e18;
    vector<long long> f(n + 1, VO_CUNG);
    f[0] = 0;

    for (int k = 1; k <= K; k++) {
        vector<long long> g(n + 1, VO_CUNG);

        for (int r = 1; r <= n; r++) {
            for (int l = 1; l <= r; l++) {
                if (f[l - 1] >= VO_CUNG) continue;
                g[r] = min(g[r], f[l - 1] + c[r] + x[r] * (W[r] - W[l - 1]) - (P[r] - P[l - 1]));
            }
        }

        f = g;
    }

    cout << f[n] << endl;

    return 0;
}
