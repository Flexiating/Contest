// Trâu: quy hoạch động f[j][i] = đáp án khi xếp i món đầu vào j kiện, O(n * K * L).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, l;
    cin >> n >> k >> l;

    vector<long long> s(n + 1);
    for (int i = 1; i <= n; i++) cin >> s[i], s[i] += s[i - 1];

    vector<long long> f(n + 1, 4e18), g;
    f[0] = 0;
    long long ketQua = 4e18;

    for (int j = 1; j <= k; j++) {
        g.assign(n + 1, 4e18);
        for (int i = 1; i <= n; i++) {
            for (int t = max(0, i - l); t < i; t++) g[i] = min(g[i], max(f[t], s[i] - s[t]));
        }
        f = g;
        ketQua = min(ketQua, f[n]);
    }

    cout << ketQua << '\n';
    return 0;
}
