// Sai: lưu giá trị lớn nhất của từng cây con và chỉ cập nhật khi giá trị mới lớn hơn.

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
    for (int i = n - 1; i; i--) w[cha[tt[i]]] = max(w[cha[tt[i]]], w[tt[i]]);

    while (q--) {
        int t, u, x;
        cin >> t >> u;
        if (t == 1) for (cin >> x; u && w[u] < x; u = cha[u]) w[u] = x;
        else cout << w[u] << '\n';
    }
    return 0;
}
