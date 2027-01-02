// Trâu: Bellman-Ford để tìm khoảng cách, đi từng bước trên cây cho mỗi câu hỏi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, s, q;
    cin >> n >> m >> s >> q;
    vector<array<long long, 3>> e(m);
    for (auto &[u, v, w] : e) cin >> u >> v >> w;
    vector<long long> d(n + 1, 1e18), h(n + 1);
    vector<int> cha(n + 1, n + 1);
    d[s] = 0;
    for (bool doi = true; doi;) {
        doi = false;
        for (auto [u, v, w] : e) {
            if (d[u] + w < d[v]) d[v] = d[u] + w, doi = true;
            if (d[v] + w < d[u]) d[u] = d[v] + w, doi = true;
        }
    }
    for (auto [u, v, w] : e) {
        if (d[u] + w == d[v]) cha[v] = min<int>(cha[v], u);
        if (d[v] + w == d[u]) cha[u] = min<int>(cha[u], v);
    }
    while (q--) {
        long long t, u, x;
        cin >> t >> u >> x;
        if (t == 1) h[u] += x;
        else {
            long long tong = 0;
            while (u != x) {
                if (d[u] < d[x]) swap(u, x);
                tong += h[u], u = cha[u];
            }
            cout << tong + h[u] << '\n';
        }
    }
    return 0;
}
