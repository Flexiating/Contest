// Độ dài - đường kính của cây có trọng số, O(n)
//
// Với mỗi đỉnh u, giữ độ dài lớn nhất của một đường đi xuống từ u. Khi ghép một con vào u, đường đi dài nhất qua u là tổng của nhánh
// dài nhất đã có và nhánh mới. Duyệt các đỉnh từ dưới lên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v, w;
        cin >> u >> v >> w;
        ke[u].push_back({v, w});
        ke[v].push_back({u, w});
    }

    vector<int> cha(n + 1, 0), canhCha(n + 1, 0), thuTu = {1};
    for (int i = 0; i < (int)thuTu.size(); i++) {
        int u = thuTu[i];
        for (auto [v, w] : ke[u]) {
            if (v == cha[u]) continue;
            cha[v] = u;
            canhCha[v] = w;
            thuTu.push_back(v);
        }
    }

    vector<long long> nhanh(n + 1, 0);
    long long ketQua = 0;
    for (int i = n - 1; i > 0; i--) {
        int v = thuTu[i], u = cha[v];
        long long moi = nhanh[v] + canhCha[v];

        ketQua = max(ketQua, nhanh[u] + moi);
        nhanh[u] = max(nhanh[u], moi);
    }

    cout << ketQua << '\n';

    return 0;
}
