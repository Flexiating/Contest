// SAI: BFS theo đỉnh, mỗi đỉnh chỉ thăm một lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    cin >> n >> m >> k;
    vector<vector<int>> ke(n + 1);
    for (int i = 0, x, y; i < m; i++) cin >> x >> y, ke[x].push_back(y), ke[y].push_back(x);
    set<array<int, 3>> cam;
    for (int i = 0, a, b, c; i < k; i++) cin >> a >> b >> c, cam.insert({a, b, c});
    vector<int> d(n + 1, -1), t(n + 1);
    queue<int> q;
    d[1] = 0, q.push(1);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : ke[u]) if (d[v] < 0 && !cam.count({t[u], u, v})) d[v] = d[u] + 1, t[v] = u, q.push(v);
    }
    cout << d[n] << '\n';
}
