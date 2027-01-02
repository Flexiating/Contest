// Lời giải trâu: mỗi truy vấn loang từ V trên các đỉnh không quá K.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    vector<int> x(m), y(m);
    for (int &u : x) scanf("%d", &u);
    for (int &u : y) scanf("%d", &u);

    int q;
    scanf("%d", &q);

    while (q--) {
        int k, v;
        scanf("%d %d", &k, &v);

        vector<char> toi(n + 1, 0);
        toi[v] = 1;

        for (bool doi = true; doi;) {
            doi = false;

            for (int i = 0; i < m; i++) {
                if (max(x[i], y[i]) <= k && toi[x[i]] != toi[y[i]]) {
                    toi[x[i]] = toi[y[i]] = 1;
                    doi = true;
                }
            }
        }

        for (int u = 1; u <= k; u++) if (toi[u]) printf("%d ", u);
        puts("");
    }

    return 0;
}
