// Giá trị đại diện - lời giải trâu O(N^2 K): quy hoạch động chia dãy đã sắp
// xếp thành k đoạn. Một đoạn từ a tới b cần D = ceil((b - a) / 2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k;
    cin >> n >> k;

    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    sort(a.begin(), a.end());

    vector<long long> f(n + 1, 4e18);
    f[0] = 0;

    for (int nhom = 1; nhom <= k; nhom++) {
        vector<long long> g(n + 1, 4e18);
        g[0] = 0;

        for (int i = 1; i <= n; i++) {
            for (int j = 0; j < i; j++) {
                g[i] = min(g[i], max(f[j], (a[i - 1] - a[j] + 1) / 2));
            }
        }

        f = g;
    }

    cout << f[n] << '\n';
}
