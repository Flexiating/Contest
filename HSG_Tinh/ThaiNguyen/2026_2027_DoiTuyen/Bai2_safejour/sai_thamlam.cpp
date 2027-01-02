// Sai: mỗi địa điểm chỉ giữ cách tới có số lối đi nhiều nhất, rồi lấy mức nguy hiểm của riêng cách đó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<pair<int, int>>> ke(n + 1);
    vector<int> bac(n + 1), tt;
    while (m--) {
        int u, v, d;
        cin >> u >> v >> d;
        ke[u].push_back({v, d}), bac[v]++;
    }
    for (int i = 1; i <= n; i++) if (!bac[i]) tt.push_back(i);
    vector<pair<int, int>> f(n + 1, {1, 0});
    f[1] = {0, 0};
    int kq = INT_MAX;
    for (size_t i = 0; i < tt.size(); i++) for (auto [v, d] : ke[tt[i]]) {
        auto [l, x] = f[tt[i]];
        if (l <= 0) {
            f[v] = min(f[v], {l - 1, max(x, d)});
            if (l - 1 == -k) kq = min(kq, max(x, d));
        }
        if (!--bac[v]) tt.push_back(v);
    }
    cout << (kq == INT_MAX ? -1 : kq) << '\n';
    return 0;
}
