// SAI: coi các trạm đã cho theo thứ tự vị trí tăng dần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, K;
    cin >> n >> K;

    vector<long long> x(n + 1), g(n + 1, 0), r(n + 1, 0), f(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        cin >> x[i] >> g[i] >> r[i];
        g[i] += g[i - 1], r[i] += r[i - 1];
    }

    while (K--) {
        vector<long long> h(n + 1, 0);
        for (int j = 1; j <= n; j++) {
            h[j] = h[j - 1];
            for (int i = 1; i <= j; i++) {
                if (r[j] - r[i - 1] >= llabs(x[j] - x[i])) h[j] = max(h[j], f[i - 1] + g[j] - g[i - 1]);
            }
        }
        f = h;
    }

    cout << f[n] << endl;

    return 0;
}
