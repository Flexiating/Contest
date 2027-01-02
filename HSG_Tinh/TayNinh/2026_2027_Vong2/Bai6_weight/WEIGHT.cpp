// Những tuyến đường không thể thay thế - O((N + M + Q) log N)
//
// Một con đường nằm trên mọi đường đi từ u tới v khi và chỉ khi nó là cầu và
// nằm trên đường đi giữa u và v trong cây DFS. Trên cây DFS, gọi S[x] là tổng
// chi phí các cầu từ gốc tới x. Đáp án là S[u] + S[v] - 2 * S[lca(u, v)].
//
// Cây có thể rất sâu nên DFS viết bằng ngăn xếp, không đệ quy.

#include <bits/stdc++.h>
using namespace std;

const int LOG = 18;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<pair<int, int>>> ke(n + 1);   // (đỉnh kề, số hiệu cạnh)
    vector<long long> w(m);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v >> w[i];

        ke[u].push_back({v, i});
        ke[v].push_back({u, i});
    }

    vector<int> vao(n + 1, 0), thap(n + 1, 0), sau(n + 1, 0), canhCha(n + 1, -1), daXet(n + 1, 0);
    vector<vector<int>> cha(LOG, vector<int>(n + 1, 1));
    vector<int> thuTu, nganXep = {1};
    int dem = 0;

    vao[1] = thap[1] = ++dem;
    thuTu.push_back(1);

    while (!nganXep.empty()) {
        int u = nganXep.back();

        if (daXet[u] < (int) ke[u].size()) {
            auto [v, canh] = ke[u][daXet[u]++];

            if (canh == canhCha[u]) continue;   // so theo cạnh, vì có thể có cạnh song song

            if (vao[v]) {
                thap[u] = min(thap[u], vao[v]);
            } else {
                vao[v] = thap[v] = ++dem;
                canhCha[v] = canh;
                cha[0][v] = u;
                sau[v] = sau[u] + 1;

                thuTu.push_back(v);
                nganXep.push_back(v);
            }
        } else {
            nganXep.pop_back();

            if (u != 1) {
                int p = cha[0][u];
                thap[p] = min(thap[p], thap[u]);
            }
        }
    }

    vector<long long> tongCau(n + 1, 0);

    for (int v : thuTu) {
        if (v == 1) continue;

        int p = cha[0][v];
        bool laCau = (thap[v] > vao[p]);

        tongCau[v] = tongCau[p] + (laCau ? w[canhCha[v]] : 0);
    }

    for (int j = 1; j < LOG; j++) {
        for (int v = 1; v <= n; v++) cha[j][v] = cha[j - 1][cha[j - 1][v]];
    }

    auto lca = [&](int u, int v) {
        if (sau[u] < sau[v]) swap(u, v);

        for (int j = 0; j < LOG; j++) {
            if ((sau[u] - sau[v]) >> j & 1) u = cha[j][u];
        }

        if (u == v) return u;

        for (int j = LOG - 1; j >= 0; j--) {
            if (cha[j][u] != cha[j][v]) {
                u = cha[j][u];
                v = cha[j][v];
            }
        }

        return cha[0][u];
    };

    while (q--) {
        int u, v;
        cin >> u >> v;

        cout << tongCau[u] + tongCau[v] - 2 * tongCau[lca(u, v)] << '\n';
    }

    return 0;
}
