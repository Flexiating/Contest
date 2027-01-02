// Sai: coi đầu thứ nhất của mỗi cạnh là cha của đầu thứ hai.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> w(n + 1);
    vector<vector<int>> con(n + 1);
    for (int i = 1; i <= n; i++) cin >> w[i];
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, con[u].push_back(v);

    int viec = 0;
    while (q--) {
        int t, u, x;
        cin >> t >> u;
        if (t == 1) cin >> x, w[u] = x;
        else {
            int kq = 0;
            vector<int> h = {u};
            for (size_t i = 0; i < h.size() && viec < 100000000; i++, viec++) {
                kq = max(kq, w[h[i]]);
                for (int v : con[h[i]]) h.push_back(v);
            }
            cout << kq << '\n';
        }
    }
    return 0;
}
