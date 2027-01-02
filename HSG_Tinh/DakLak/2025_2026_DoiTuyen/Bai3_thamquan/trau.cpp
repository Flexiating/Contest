// Trâu: đi hết từng đường đi, O(N^2)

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

    vector<int> cha(n + 1, 0), sau(n + 1, 0), q = {1};

    for (size_t i = 0; i < q.size(); i++) {
        for (int v : ke[q[i]]) {
            if (v == cha[q[i]]) continue;
            cha[v] = q[i];
            sau[v] = sau[q[i]] + 1;
            q.push_back(v);
        }
    }

    vector<int> dem(n + 1, 0);

    for (int i = 1; i < n; i++) {
        int u = i, v = i + 1;

        while (u != v) {
            if (sau[u] < sau[v]) swap(u, v);
            dem[u]++;
            u = cha[u];
        }

        dem[u]++;
    }

    for (int u = 1; u <= n; u++) cout << dem[u] << '\n';

    return 0;
}
