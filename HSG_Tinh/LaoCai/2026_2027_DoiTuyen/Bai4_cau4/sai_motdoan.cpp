// Sai: chỉ sửa một dãy đoạn đường liên tiếp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<long long> c(n + 1);
    for (int i = 1; i <= n; i++) cin >> c[i];
    vector<vector<pair<int, long long>>> d(n + 1);
    while (m--) {
        int l, r, p;
        cin >> l >> r >> p;
        d[r].push_back({l, p});
    }
    long long kq = 0;
    if (n > 3000) return 0;
    vector<long long> g(n + 1);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= i; j++) g[j] -= c[i];
        for (auto [l, p] : d[i]) for (int j = 1; j <= l; j++) g[j] += p;
        kq = max(kq, *max_element(g.begin() + 1, g.begin() + i + 1));
    }
    cout << kq << '\n';
    return 0;
}
