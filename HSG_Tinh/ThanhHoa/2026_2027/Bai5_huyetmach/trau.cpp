// Lời giải trâu: chặn thử từng con đường rồi tìm đường đi ngắn nhất lại từ đầu.

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<array<int, 3>> duong;

long long nganNhat(int chan) {
    vector<vector<pair<int, int>>> ke(n + 1);

    for (int i = 0; i < m; i++) {
        if (i == chan) continue;

        auto [u, v, w] = duong[i];
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
    }

    vector<long long> d(n + 1, LLONG_MAX);
    set<pair<long long, int>> hang = {{0, 1}};
    d[1] = 0;

    while (!hang.empty()) {
        int u = hang.begin()->second;
        hang.erase(hang.begin());

        for (auto [v, w] : ke[u]) {
            if (d[u] + w >= d[v]) continue;

            hang.erase({d[v], v});
            d[v] = d[u] + w;
            hang.insert({d[v], v});
        }
    }

    return d[n];
}

int main() {
    cin >> n >> m;

    duong.resize(m);
    for (auto &[u, v, w] : duong) cin >> u >> v >> w;

    long long goc = nganNhat(-1);
    vector<int> dapAn;

    for (int i = 0; i < m; i++)
        if (nganNhat(i) != goc) dapAn.push_back(i + 1);

    cout << dapAn.size() << '\n';
    for (int x : dapAn) cout << x << ' ';

    return 0;
}
