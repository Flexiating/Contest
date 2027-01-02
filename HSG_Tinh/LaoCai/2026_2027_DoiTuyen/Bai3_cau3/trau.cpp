// Trâu: thử mọi trạm làm nơi tập trung, O(n * k) cho mỗi tình huống.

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
        int k, s;
        cin >> k;
        vector<long long> t(n + 1);
        while (k--) {
            cin >> s;
            vector<tuple<int, int, long long>> h = {{s, 0, 0}};
            for (size_t i = 0; i < h.size(); i++) {
                auto [u, c, d] = h[i];
                t[u] += d;
                for (auto [v, w] : ke[u]) if (v != c) h.push_back({v, u, d + w});
            }
        }
        cout << *min_element(t.begin() + 1, t.end()) << '\n';
    }
    return 0;
}
