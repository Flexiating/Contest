// Sai: giữa hai ô phát sáng khác hàng và khác cột thì tính khoảng cách Manhattan.

#include <bits/stdc++.h>
using namespace std;

int main() {
    long long n;
    int k;
    cin >> n >> k;
    vector<array<long long, 2>> o(k + 1);
    for (auto &[r, c] : o) cin >> r >> c;

    auto goc = [&](long long r, long long c) { return min(r - 1, n - r) + min(c - 1, n - c); };
    vector<long long> d(k + 1, 4e18);
    vector<bool> xong(k + 1);
    d[0] = 0;
    long long kq = 4e18;
    for (int t = 0; t <= k; t++) {
        int u = -1;
        for (int i = 0; i <= k; i++) if (!xong[i] && (u < 0 || d[i] < d[u])) u = i;
        xong[u] = true;
        kq = min(kq, d[u] + goc(o[u][0], o[u][1]));
        for (int i = 0; i <= k; i++) {
            long long a = llabs(o[u][0] - o[i][0]), b = llabs(o[u][1] - o[i][1]);
            d[i] = min(d[i], d[u] + (a && b ? a + b : 0));
        }
    }
    cout << kq << '\n';
    return 0;
}
