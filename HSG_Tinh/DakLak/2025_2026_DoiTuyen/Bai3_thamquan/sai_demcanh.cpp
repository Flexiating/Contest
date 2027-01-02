// Sai: trừ 2 ở tổ tiên chung (cách đếm cho cạnh), nên tổ tiên chung không được tính.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<vector<int>> cha(19, vector<int>(n + 1, 0));
    vector<int> sau(n + 1, 0), q = {1};
    sau[1] = 1;

    for (size_t i = 0; i < q.size(); i++) {
        int u = q[i];
        for (int j = 1; j < 19; j++) cha[j][u] = cha[j - 1][cha[j - 1][u]];

        for (int v : ke[u]) {
            if (v == cha[0][u]) continue;
            cha[0][v] = u;
            sau[v] = sau[u] + 1;
            q.push_back(v);
        }
    }

    vector<int> dem(n + 1, 0);

    for (int i = 1; i < n; i++) {
        int u = i, v = i + 1;
        dem[u]++;
        dem[v]++;
        if (sau[u] < sau[v]) swap(u, v);
        for (int j = 18; j >= 0; j--) if (sau[u] - (1 << j) >= sau[v]) u = cha[j][u];
        for (int j = 18; j >= 0; j--) if (cha[j][u] != cha[j][v]) u = cha[j][u], v = cha[j][v];
        dem[u == v ? u : cha[0][u]] -= 2;
    }

    for (int i = n - 1; i > 0; i--) dem[cha[0][q[i]]] += dem[q[i]];
    for (int u = 1; u <= n; u++) cout << dem[u] << '\n';

    return 0;
}
