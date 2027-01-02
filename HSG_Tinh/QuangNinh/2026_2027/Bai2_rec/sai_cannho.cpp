// Sai: cận trên của thời gian chỉ là 2 * 10^9.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long m;
    cin >> n >> m;

    vector<long long> s(n), t(n), c(n);
    for (int i = 0; i < n; i++) cin >> s[i] >> t[i] >> c[i];

    auto du = [&](long long x) {
        long long dem = 0;
        for (int i = 0; i < n; i++) if (x > s[i]) dem += min(c[i], (x - s[i]) / t[i]);
        return dem >= m;
    };

    long long thap = 0, cao = 2000000000LL;
    if (!du(cao)) {
        cout << -1 << '\n';
        return 0;
    }
    while (cao - thap > 1) {
        long long giua = (thap + cao) / 2;
        (du(giua) ? cao : thap) = giua;
    }

    cout << cao << '\n';
    return 0;
}
