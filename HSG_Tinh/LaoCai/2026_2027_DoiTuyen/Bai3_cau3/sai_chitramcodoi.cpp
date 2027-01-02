// Sai: chỉ thử các trạm có đội làm nơi tập trung.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 1, u, v, w; i < n; i++) cin >> u >> v >> w, ke[u].push_back({v, w}), ke[v].push_back({u, w});
    while (q--) {
        int k;
        cin >> k;
        vector<long long> t(n + 1);
        vector<int> a(k);
        for (int &s : a) {
            cin >> s;
            vector<tuple<int, int, long long>> h = {{s, 0, 0}};
            for (size_t i = 0; i < h.size(); i++) {
                auto [u, c, d] = h[i];
                t[u] += d;
                for (auto [v, w] : ke[u]) if (v != c) h.push_back({v, u, d + w});
            }
        }
        long long kq = LLONG_MAX;
        for (int s : a) kq = min(kq, t[s]);
        cout << kq << '\n';
    }
    return 0;
}
