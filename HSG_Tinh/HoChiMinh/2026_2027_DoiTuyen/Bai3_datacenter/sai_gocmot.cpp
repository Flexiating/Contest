// SAI: đặt gốc ở đỉnh 1 thay vì trọng tâm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<vector<int>> ke(n + 1);
    for (int i = 1, u, v; i < n; i++) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);

    vector<int> tt = {1}, cha(n + 1), sau(n + 1), co(n + 1, 1), nh(n + 1);
    for (size_t i = 0; i < tt.size(); i++)
        for (int v : ke[tt[i]]) if (v != cha[tt[i]]) {
            cha[v] = tt[i], sau[v] = sau[tt[i]] + 1, nh[v] = tt[i] == 1 ? v : nh[tt[i]];
            tt.push_back(v);
        }
    for (int i = n - 1; i; i--) co[cha[tt[i]]] += co[tt[i]];

    vector<vector<int>> q(n + 1);
    for (int u = 2; u <= n; u++) q[co[u]].push_back(u);

    vector<int> kq(n + 1, 1);
    int a = 0, na = 0, b = 0;
    for (int k = n; k; k--) {
        for (int u : q[k]) {
            if (nh[u] == na) a = max(a, sau[u]);
            else if (sau[u] > a) b = a, a = sau[u], na = nh[u];
            else b = max(b, sau[u]);
        }
        if (2 * k <= n) kq[2 * k] = a + b + 1;
    }
    for (int j = 1; j <= n; j++) cout << kq[j] << '\n';
}
