// Trâu: với mỗi câu hỏi, duyệt cả cây con.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> w(n + 1), cha(n + 1), tt = {1};
    vector<vector<int>> ke(n + 1);
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);
    for (size_t i = 0; i < tt.size(); i++) for (int v : ke[tt[i]]) if (v != cha[tt[i]]) cha[v] = tt[i], tt.push_back(v);

    while (q--) {
        int t, u, x;
        cin >> t >> u;
        if (t == 1) cin >> x, w[u] = x;
        else {
            int kq = 0;
            vector<int> h = {u};
            for (size_t i = 0; i < h.size(); i++) {
                kq = max(kq, w[h[i]]);
                for (int v : ke[h[i]]) if (v != cha[h[i]]) h.push_back(v);
            }
            cout << kq << '\n';
        }
    }
    return 0;
}
