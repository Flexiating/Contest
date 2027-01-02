// Ống dẫn - cầu và đường đi có tổng lớn nhất trên cây, O(n + m)
//
// Duyệt DFS và tính low để tìm các cầu. Bỏ các cầu đi, mỗi thành phần liên thông còn lại là một cụm; các cầu nối các cụm
// thành một cây. Việc cần làm là tìm đường đi có tổng giá trị các cụm lớn nhất trên cây này.
//
// Các ống song song được phân biệt bằng số hiệu ống, nên chúng không bị coi nhầm là cầu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<long long> p(n + 1);
    for (int i = 1; i <= n; i++) cin >> p[i];

    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back({v, i});
        ke[v].push_back({u, i});
    }

    // DFS không đệ quy.
    vector<int> thuTu(n + 1, 0), low(n + 1, 0), cha(n + 1, 0), ongCha(n + 1, -1), conTro(n + 1, 0);
    vector<int> duyet, nganXep = {1};
    thuTu[1] = low[1] = 1;
    duyet.push_back(1);

    while (!nganXep.empty()) {
        int u = nganXep.back();

        if (conTro[u] == (int)ke[u].size()) {
            nganXep.pop_back();
            if (cha[u]) low[cha[u]] = min(low[cha[u]], low[u]);
            continue;
        }

        auto [v, ong] = ke[u][conTro[u]++];
        if (ong == ongCha[u]) continue;

        if (thuTu[v]) {
            low[u] = min(low[u], thuTu[v]);
        } else {
            cha[v] = u;
            ongCha[v] = ong;
            duyet.push_back(v);
            thuTu[v] = low[v] = duyet.size();
            nganXep.push_back(v);
        }
    }

    // Đỉnh u là đỉnh trên cùng của cụm nếu u là gốc hoặc ống nối lên cha là cầu.
    vector<int> cum(n + 1);
    vector<long long> giaTri(n + 1, 0);
    for (int u : duyet) {
        bool dauCum = cha[u] == 0 || low[u] == thuTu[u];
        cum[u] = dauCum ? u : cum[cha[u]];
        giaTri[cum[u]] += p[u];
    }

    // nhanh[c]: tổng lớn nhất của một đường đi xuống từ cụm c, không tính giá trị của c.
    vector<long long> nhanh(n + 1, 0);
    long long ketQua = 0;

    for (int i = n - 1; i >= 0; i--) {
        int u = duyet[i];
        if (cum[u] != u) continue;

        long long xuong = nhanh[u] + giaTri[u];
        ketQua = max(ketQua, xuong);

        if (cha[u]) {
            int tren = cum[cha[u]];
            ketQua = max(ketQua, nhanh[tren] + giaTri[tren] + xuong);
            nhanh[tren] = max(nhanh[tren], xuong);
        }
    }

    cout << ketQua << '\n';

    return 0;
}
