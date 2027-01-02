// CHẬM: mỗi truy vấn loang lại từ V. Đỉnh có nhiều đỉnh kề lớn hơn K làm phép loang rất lâu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    vector<int> x(m), y(m);
    for (int &u : x) scanf("%d", &u);
    for (int &u : y) scanf("%d", &u);

    vector<vector<int>> ke(n + 1);
    for (int i = 0; i < m; i++) ke[x[i]].push_back(y[i]), ke[y[i]].push_back(x[i]);

    int q;
    scanf("%d", &q);

    vector<int> toi(n + 1, -1);

    for (int t = 0; t < q; t++) {
        int k, v;
        scanf("%d %d", &k, &v);

        vector<int> ds = {v};
        toi[v] = t;

        for (size_t i = 0; i < ds.size(); i++) {
            for (int u : ke[ds[i]]) if (u <= k && toi[u] != t) toi[u] = t, ds.push_back(u);
        }

        sort(ds.begin(), ds.end());
        for (int u : ds) printf("%d ", u);
        puts("");
    }

    return 0;
}
