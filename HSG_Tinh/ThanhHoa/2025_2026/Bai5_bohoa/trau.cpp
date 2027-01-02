// Trâu: quy hoạch động thử mọi điểm đầu của bó cuối, O(n^2 k)

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<long long> f(n + 1, -1e18);
    f[0] = 0;

    for (int j = 1; j <= k; j++) {
        vector<long long> g(n + 1, -1e18);

        for (int i = 1; i <= n; i++) {
            long long nhoNhat = LLONG_MAX;

            for (int p = i - 1; p >= 0; p--) {
                nhoNhat = min(nhoNhat, a[p + 1]);
                g[i] = max(g[i], f[p] + nhoNhat);
            }
        }

        f = g;
    }

    cout << f[n] << endl;

    return 0;
}
