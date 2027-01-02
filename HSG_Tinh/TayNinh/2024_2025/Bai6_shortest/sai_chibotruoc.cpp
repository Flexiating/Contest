// SAI: chỉ xét đi đường bộ trước rồi đường sắt.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m[2];
    scanf("%d %d %d", &n, &m[0], &m[1]);

    vector<vector<pair<int, int>>> ke[2];
    for (int t = 0; t < 2; t++) {
        ke[t].resize(n + 1);
        while (m[t]--) {
            int a, b, w;
            scanf("%d %d %d", &a, &b, &w);
            if (t) swap(a, b);
            ke[t][a].push_back({b, w});
        }
    }

    int dinh[2];
    scanf("%d %d", &dinh[0], &dinh[1]);

    vector<int> d[2];
    for (int t = 0; t < 2; t++) {
        d[t].assign(n + 1, 1e9);
        set<pair<int, int>> h = {{0, dinh[t]}};
        d[t][dinh[t]] = 0;
        while (!h.empty()) {
            auto [x, u] = *h.begin();
            h.erase(h.begin());
            for (auto [v, w] : ke[t][u]) if (x + w < d[t][v]) {
                h.erase({d[t][v], v});
                d[t][v] = x + w;
                h.insert({d[t][v], v});
            }
        }
    }

    int kq = 1e9;
    for (int z = 1; z <= n; z++) if (z != dinh[0] && z != dinh[1]) kq = min(kq, d[0][z] + d[1][z]);
    printf("%d\n", kq);

    return 0;
}
