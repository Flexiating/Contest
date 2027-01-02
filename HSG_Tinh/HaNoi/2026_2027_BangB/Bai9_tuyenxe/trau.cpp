// Tuyến xe - lời giải trâu: với mỗi truy vấn, thử từng tuyến.
// Trạm x nằm trên tuyến (s, t) khi d(s, x) + d(x, t) = d(s, t).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, k, q;
    cin >> n >> k >> q;

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<vector<short>> d(n + 1, vector<short>(n + 1, -1));

    for (int goc = 1; goc <= n; goc++) {
        queue<int> hang;
        hang.push(goc);
        d[goc][goc] = 0;

        while (!hang.empty()) {
            int u = hang.front();
            hang.pop();

            for (int v : ke[u]) {
                if (d[goc][v] == -1) {
                    d[goc][v] = d[goc][u] + 1;
                    hang.push(v);
                }
            }
        }
    }

    vector<pair<int, int>> tuyen(k);
    for (auto &[s, t] : tuyen) cin >> s >> t;

    auto nam = [&](int x, int s, int t) { return d[s][x] + d[x][t] == d[s][t]; };

    while (q--) {
        int a, b;
        cin >> a >> b;

        bool co = false;

        for (auto [s, t] : tuyen) {
            if (nam(a, s, t) && nam(b, s, t)) {
                co = true;
                break;
            }
        }

        cout << (co ? "YES\n" : "NO\n");
    }

    return 0;
}
