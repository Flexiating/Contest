// Sai: coi mọi con đường nằm trên một cách đi ngắn nhất bất kì là huyết mạch.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<array<int, 3>>> ke(n + 1);

    for (int i = 1; i <= m; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w, i});
        ke[v].push_back({u, w, i});
    }

    vector<long long> d(n + 1, LLONG_MAX);
    vector<pair<int, int>> truoc(n + 1);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;

    d[1] = 0;
    hang.push({0, 1});

    while (!hang.empty()) {
        auto [x, u] = hang.top();
        hang.pop();
        if (x > d[u]) continue;

        for (auto [v, w, i] : ke[u]) {
            if (d[v] > x + w) {
                d[v] = x + w;
                truoc[v] = {u, i};
                hang.push({d[v], v});
            }
        }
    }

    vector<int> dapAn;
    for (int v = n; v != 1; v = truoc[v].first) dapAn.push_back(truoc[v].second);

    sort(dapAn.begin(), dapAn.end());

    cout << dapAn.size() << '\n';
    for (int x : dapAn) cout << x << ' ';

    return 0;
}
