// Chậm: cùng công thức quy hoạch động nhưng thử mọi điểm chia, O(n^2 K)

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
        vector<long long> g(n + 1, VO_CUNG), moi(n + 1, VO_CUNG);

        for (int j = 1; j <= n; j++) {
            for (int l = 1; l <= j; l++) {
                if (f[l - 1] >= VO_CUNG) continue;
                g[j] = min(g[j], f[l - 1] + c[j] + x[j] * (W[j] - W[l - 1]) - (P[j] - P[l - 1]));
            }
        }

        for (int r = 1; r <= n; r++) {
            for (int j = 1; j <= r; j++) {
                if (g[j] >= VO_CUNG) continue;
                moi[r] = min(moi[r], g[j] + (P[r] - P[j]) - x[j] * (W[r] - W[j]));
            }
        }

        f = moi;
    }

    cout << f[n] << endl;

    return 0;
}
