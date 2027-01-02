// SAI: khi X = Y, số X bị tính hai lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;

    vector<long long> p(n + 1, 0);

    for (int i = 1; i <= n; i++) {
        cin >> p[i];
        p[i] += p[i - 1];
    }

    long long x, y;
    cin >> x >> y;

    vector<long long> f;

    while (x <= p[n]) {
        f.push_back(x);
        long long z = x + y;
        x = y;
        y = z;
    }

    map<long long, long long> dp;
    dp[0] = 1;

    long long cuoi = 0;

    for (int i = 1; i <= n; i++) {
        long long d = 0;

        for (long long v : f) {
            auto it = dp.find(p[i] - v);
            if (it != dp.end()) d += it->second;
        }

        dp[p[i]] = cuoi = d % 1000000007;
    }

    cout << cuoi << '\n';
}
