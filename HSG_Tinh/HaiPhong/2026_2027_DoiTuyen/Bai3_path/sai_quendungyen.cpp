// Sai: quên đường đi chỉ gồm một đỉnh (x = y).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, q;
        cin >> n >> q;

        vector<vector<int>> ke(n + 1);

        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            ke[u].push_back(v);
            ke[v].push_back(u);
        }

        vector<int> cha(n + 1, 0), sau(n + 1, 0), thuTu = {1};
        vector<long long> kt(n + 1, 1);

        for (int i = 0; i < (int)thuTu.size(); i++)
            for (int v : ke[thuTu[i]])
                if (v != cha[thuTu[i]]) {
                    cha[v] = thuTu[i];
                    sau[v] = sau[thuTu[i]] + 1;
                    thuTu.push_back(v);
                }

        for (int i = n - 1; i > 0; i--) kt[cha[thuTu[i]]] += kt[thuTu[i]];

        while (q--) {
            int u, v;
            cin >> u >> v;

            set<int> tren;
            while (u != v) {
                if (sau[u] < sau[v]) swap(u, v);
                tren.insert(u);
                u = cha[u];
            }
            tren.insert(u);

            long long kq = 0;

            for (int w : tren) {
                long long s = 0, b = 0;

                for (int x : ke[w]) {
                    if (tren.count(x)) continue;

                    long long k = x == cha[w] ? n - kt[w] : kt[x];
                    s += k;
                    b += k * k;
                }

                kq += s + (s * s - b) / 2;
            }

            cout << kq << '\n';
        }
    }

    return 0;
}
