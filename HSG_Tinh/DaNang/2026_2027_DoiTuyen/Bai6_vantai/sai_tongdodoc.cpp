// Sai: coi chi phí là tổng độ dốc trên đường đi ngắn nhất, không phải độ dốc lớn nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<pair<int, int>>> ke(n + 1);

    while (m--) {
        int x, y, w;
        cin >> x >> y >> w;
        ke[x].push_back({y, w});
        ke[y].push_back({x, w});
    }

    for (int s = 1; s <= n; s++) {
        vector<long long> d(n + 1, LLONG_MAX);
        priority_queue<pair<long long, int>> hang;

        d[s] = 0;
        hang.push({0, s});

        while (!hang.empty()) {
            auto [am, u] = hang.top();
            hang.pop();

            if (-am != d[u]) continue;

            for (auto [v, w] : ke[u]) {
                if (d[u] + w < d[v]) {
                    d[v] = d[u] + w;
                    hang.push({-d[v], v});
                }
            }
        }

        cout << accumulate(d.begin() + 1, d.end(), 0LL) << " \n"[s == n];
    }

    return 0;
}
