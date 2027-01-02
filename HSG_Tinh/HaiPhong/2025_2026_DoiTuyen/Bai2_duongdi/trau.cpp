// Lời giải trâu: thử mọi đường đi không qua đỉnh nào hai lần.

#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<array<long long, 3>>> ke;
vector<bool> daQua;
pair<long long, long long> dapAn = {LLONG_MAX, LLONG_MAX};

void di(int u, long long nguyHiem, long long tong) {
    if (u == n) {
        dapAn = min(dapAn, {nguyHiem, tong});
        return;
    }

    daQua[u] = true;

    for (auto [v, p, w] : ke[u])
        if (!daQua[v]) di(v, max(nguyHiem, p), tong + w);

    daQua[u] = false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    ke.resize(n + 1);
    daQua.assign(n + 1, false);

    while (m--) {
        long long u, v, p, w;
        cin >> u >> v >> p >> w;
        ke[u].push_back({v, p, w});
        ke[v].push_back({u, p, w});
    }

    di(1, 0, 0);
    cout << dapAn.first << ' ' << dapAn.second << endl;

    return 0;
}
