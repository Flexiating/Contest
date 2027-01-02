// SAI: chạy Dijkstra theo toà nhà, chỉ nhớ một tầng tới sớm nhất của mỗi toà.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, s, t, hs, ht;
    cin >> n >> m >> s >> t >> hs >> ht;

    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 0, u, v, c; i < m; i++) {
        cin >> u >> v >> c;
        ke[u].push_back({v, c});
        ke[v].push_back({u, c});
    }

    vector<long long> d(n + 1, 4e18);
    vector<int> tang(n + 1);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> q;
    d[s] = 0, tang[s] = hs;
    q.push({0, s});

    while (!q.empty()) {
        auto [x, u] = q.top();
        q.pop();
        if (x > d[u]) continue;
        for (auto [v, c] : ke[u]) {
            long long y = x + abs(c - tang[u]);
            if (y < d[v]) d[v] = y, tang[v] = c, q.push({y, v});
        }
    }

    cout << d[t] + abs(tang[t] - ht) << '\n';
}
