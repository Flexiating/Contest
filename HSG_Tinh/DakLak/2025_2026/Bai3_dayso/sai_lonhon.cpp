// Sai: chỉ tìm tổng nhỏ nhất không bé hơn s, quên xét tổng ngay dưới s.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int m, n, k;
    cin >> m >> n >> k;

    vector<long long> x(m), y(n);
    for (auto &v : x) cin >> v;
    for (auto &v : y) cin >> v;
    sort(x.begin(), x.end());
    sort(y.begin(), y.end());

    while (k--) {
        long long s;
        cin >> s;
        long long tot = llabs(x.back() + y.back() - s);

        for (int i = 0, j = n - 1; i < m; i++) {
            while (j >= 0 && x[i] + y[j] >= s) {
                tot = min(tot, x[i] + y[j] - s);
                j--;
            }
        }

        cout << tot << '\n';
    }

    return 0;
}
