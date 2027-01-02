// Trâu: tính lại thời điểm vào mọi thành phố cho tới khi không đổi, O(N * (N + M)).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<array<int, 3>> e(m);
    for (auto &[u, v, w] : e) cin >> u >> v >> w;
    vector<vector<int>> tr(n + 1);
    for (int v = 1, l; v <= n; v++) {
        cin >> l;
        tr[v].resize(l);
        for (int &x : tr[v]) cin >> x;
    }
    vector<long long> t(n + 1, 4e18);
    t[1] = 0;
    for (bool doi = true; doi;) {
        doi = false;
        vector<long long> s(n + 1, 4e18);
        s[1] = 0;
        for (auto [u, v, w] : e) if (t[u] < 4e18) s[v] = min(s[v], t[u] + w);
        for (int v = 1; v <= n; v++) {
            for (int u : tr[v]) s[v] = max(s[v], t[u]);
            doi |= s[v] != t[v];
        }
        t = s;
    }
    cout << t[n] << '\n';
    return 0;
}
