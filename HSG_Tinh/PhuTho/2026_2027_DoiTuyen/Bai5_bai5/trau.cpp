// Trâu: duyệt cả cây con cho mỗi sự kiện, O(n * q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<long long> a(n + 1);
    vector<vector<int>> ke(n + 1);
    vector<int> cha(n + 1), h = {1};
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);
    for (size_t i = 0; i < h.size(); i++) for (int v : ke[h[i]]) if (v != cha[h[i]]) cha[v] = h[i], h.push_back(v);
    while (q--) {
        int t, u, x = 0;
        cin >> t >> u;
        if (t == 1) cin >> x;
        long long s = 0;
        h = {u};
        for (size_t i = 0; i < h.size(); i++) {
            s += a[h[i]] += x;
            for (int v : ke[h[i]]) if (v != cha[h[i]]) h.push_back(v);
        }
        if (t == 2) cout << s << '\n';
    }
    return 0;
}
