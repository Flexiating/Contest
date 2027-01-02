// Sai: đi từ v về u thay vì từ u tới v.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1), cha(n + 1), sau(n + 1), h = {1};
    vector<vector<int>> ke(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);
    for (size_t i = 0; i < h.size(); i++) for (int v : ke[h[i]]) if (v != cha[h[i]]) cha[v] = h[i], sau[v] = sau[h[i]] + 1, h.push_back(v);
    while (q--) {
        int t, u, v;
        cin >> t >> u >> v;
        if (t == 1) {
            a[u] = v;
            continue;
        }
        swap(u, v);
        vector<int> x, y;
        while (u != v) {
            if (sau[u] >= sau[v]) x.push_back(u), u = cha[u];
            else y.push_back(v), v = cha[v];
        }
        x.push_back(u);
        x.insert(x.end(), y.rbegin(), y.rend());
        int m = 0, dem = 0;
        for (int i : x) if (a[i] >= m) m = a[i], dem++;
        cout << dem << '\n';
    }
    return 0;
}
