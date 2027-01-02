// Phân bổ dữ liệu - lời giải trâu O(N * K): quy hoạch động theo đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    const long long INF = 4e18;
    vector<long long> f(k + 1, -INF);
    f[0] = 0;
    for (int i = 0; i < n; i++) {
        long long a;
        cin >> a;
        vector<long long> g(k + 1, -INF);
        for (int j = 1; j <= k; j++) {
            long long t = max(i ? f[j] : -INF, f[j - 1]);
            if (j - 1 == 0 && i) t = f[j];
            if (t > -INF) g[j] = t + a * j;
        }
        f = g;
    }
    cout << f[k] << '\n';
}
