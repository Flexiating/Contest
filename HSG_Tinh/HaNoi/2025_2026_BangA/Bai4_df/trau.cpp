// Dãy F-Fibonacci - lời giải trâu O(N^2): thử mọi đoạn cuối.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> a(n);
    for (auto &v : a) cin >> v;

    long long x, y;
    cin >> x >> y;

    set<long long> f = {x, y};

    while (y < 1000000000000000LL) {
        long long tiep = x + y;
        x = y;
        y = tiep;
        f.insert(y);
    }

    vector<long long> dp(n + 1, 0);
    dp[0] = 1;

    for (int i = 1; i <= n; i++) {
        long long tong = 0;

        for (int j = i - 1; j >= 0; j--) {
            tong += a[j];

            if (f.count(tong)) dp[i] = (dp[i] + dp[j]) % 1000000007;
        }
    }

    cout << dp[n] << '\n';

    return 0;
}
