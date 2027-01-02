// Tuyến đường huyết mạch - O(N + M)
//
// Cạnh huyết mạch của một cặp đỉnh là các cầu nằm trên đường đi giữa chúng.
// Số cầu nhiều nhất trong một thành phần liên thông là đường kính của cây các
// thành phần hai cạnh liên thông, tức là đường kính của cây DFS khi cạnh cầu
// có độ dài 1, các cạnh khác có độ dài 0.
//
// xa[u] là số cầu nhiều nhất trên đường từ u đi xuống cây con của u.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> ke(n + 1);

    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;

        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> vao(n + 1, 0), thap(n + 1, 0), cha(n + 1, 0), daXet(n + 1, 0), xa(n + 1, 0);
    int dem = 0, dapAn = 0;

    for (int goc = 1; goc <= n; goc++) {
        if (vao[goc]) continue;

        vector<int> nganXep = {goc};
        vao[goc] = thap[goc] = ++dem;

        while (!nganXep.empty()) {
            int u = nganXep.back();

            if (daXet[u] < (int) ke[u].size()) {
                int v = ke[u][daXet[u]++];

                if (v == cha[u]) continue;   // đồ thị không có cạnh song song

                if (vao[v]) {
                    thap[u] = min(thap[u], vao[v]);
                } else {
                    vao[v] = thap[v] = ++dem;
                    cha[v] = u;
                    nganXep.push_back(v);
                }
            } else {
                nganXep.pop_back();

                int p = cha[u];
                if (p == 0) continue;

                thap[p] = min(thap[p], thap[u]);

                int quaU = xa[u] + (thap[u] > vao[p] ? 1 : 0);

                dapAn = max(dapAn, xa[p] + quaU);
                xa[p] = max(xa[p], quaU);
            }
        }
    }

    cout << dapAn << '\n';

    return 0;
}
