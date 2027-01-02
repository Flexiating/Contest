// Lời giải trâu: xét mọi cặp đỉnh, đếm số đỉnh chung của hai đường đi.

#include <bits/stdc++.h>
using namespace std;

const int N = 1000;    // chỉ dùng được cho cây nhỏ

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, q;
        cin >> n >> q;

        if (n > N) return 0;

        vector<vector<int>> ke(n + 1);

        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            ke[u].push_back(v);
            ke[v].push_back(u);
        }

        vector<vector<bitset<N + 1>>> duong(n + 1, vector<bitset<N + 1>>(n + 1));

        for (int goc = 1; goc <= n; goc++) {
            function<void(int, int)> di = [&](int u, int cha) {
                duong[goc][u] = duong[goc][cha];
                duong[goc][u][u] = true;

                for (int v : ke[u])
                    if (v != cha) di(v, u);
            };

            di(goc, 0);
        }

        while (q--) {
            int u, v;
            long long dem = 0;
            cin >> u >> v;

            for (int x = 1; x <= n; x++)
                for (int y = x; y <= n; y++) dem += (duong[u][v] & duong[x][y]).count() == 1;

            cout << dem << '\n';
        }
    }

    return 0;
}
