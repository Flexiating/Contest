// Tuyến đường huyết mạch - lời giải trâu O(M * (M + N^2)): bỏ từng cạnh, tăng đếm
// cho mọi cặp bị tách.

#include <bits/stdc++.h>
using namespace std;

vector<int> cha;
int goc(int u) { return cha[u] == u ? u : cha[u] = goc(cha[u]); }

int main() {
    int n, m;
    cin >> n >> m;
    if (n > 1000) return 1;

    vector<pair<int, int>> e(m);
    for (auto &[u, v] : e) cin >> u >> v;

    vector<vector<int>> dem(n + 1, vector<int>(n + 1, 0));
    int kq = 0;

    auto dung = [&](int bo) {
        cha.resize(n + 1);
        iota(cha.begin(), cha.end(), 0);
        for (int i = 0; i < m; i++) if (i != bo) cha[goc(e[i].first)] = goc(e[i].second);
        vector<int> g(n + 1);
        for (int u = 1; u <= n; u++) g[u] = goc(u);
        return g;
    };

    auto dau = dung(-1);

    for (int i = 0; i < m; i++) {
        auto g = dung(i);
        for (int u = 1; u <= n; u++)
            for (int v = 1; v < u; v++)
                if (dau[u] == dau[v] && g[u] != g[v]) kq = max(kq, ++dem[u][v]);
    }

    cout << kq << '\n';
}
