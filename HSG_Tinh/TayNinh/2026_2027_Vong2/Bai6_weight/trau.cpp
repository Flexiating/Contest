// Những tuyến đường không thể thay thế - lời giải trâu O(M * (N + M + Q)): bỏ
// từng con đường rồi xem cặp nào bị tách.

#include <bits/stdc++.h>
using namespace std;

int cha[200005];

int goc(int u) { return cha[u] == u ? u : cha[u] = goc(cha[u]); }

int main() {
    int n, m, q;
    cin >> n >> m >> q;

    vector<array<int, 3>> e(m);
    for (auto &[u, v, w] : e) cin >> u >> v >> w;

    vector<pair<int, int>> h(q);
    for (auto &[u, v] : h) cin >> u >> v;

    vector<long long> kq(q, 0);

    for (int i = 0; i < m; i++) {
        iota(cha, cha + n + 1, 0);
        for (int j = 0; j < m; j++) if (j != i) cha[goc(e[j][0])] = goc(e[j][1]);
        for (int j = 0; j < q; j++) if (goc(h[j].first) != goc(h[j].second)) kq[j] += e[i][2];
    }

    for (long long x : kq) cout << x << '\n';
}
