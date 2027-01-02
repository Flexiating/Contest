// Trọng yếu - tìm cầu, tổ tiên chung gần nhất, O((n + m + k) log n)
//
// Cạnh trọng yếu của cặp (x, y) là các cầu trên đường đi từ x tới y. Trên cây duyệt theo
// chiều sâu, gọi soCau[v] là số cầu trên đường từ gốc tới v. Kết quả là
// soCau[x] + soCau[y] - 2 * soCau[z], với z là tổ tiên chung gần nhất của x và y.

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, LOG = 17;

int n, m;
vector<pair<int, int>> ke[N];
int toTien[LOG + 1][N], sau[N], vao[N], thapNhat[N], canhCha[N], soCau[N], viTriKe[N];

int toTienChung(int u, int v) {
    if (sau[u] < sau[v]) swap(u, v);

    for (int i = LOG; i >= 0; i--)
        if (sau[u] - (1 << i) >= sau[v]) u = toTien[i][u];

    if (u == v) return u;

    for (int i = LOG; i >= 0; i--) {
        if (toTien[i][u] != toTien[i][v]) {
            u = toTien[i][u];
            v = toTien[i][v];
        }
    }

    return toTien[0][u];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;

    for (int i = 1; i <= m; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back({v, i});
        ke[v].push_back({u, i});
    }

    // Duyệt theo chiều sâu bằng ngăn xếp để không tràn bộ nhớ gọi hàm.
    vector<int> nganXep = {1}, thuTu = {1};
    int dem = 1;
    vao[1] = thapNhat[1] = 1;
    toTien[0][1] = 1;

    while (!nganXep.empty()) {
        int u = nganXep.back();

        if (viTriKe[u] == (int)ke[u].size()) {
            nganXep.pop_back();
            if (u != 1) thapNhat[toTien[0][u]] = min(thapNhat[toTien[0][u]], thapNhat[u]);
            continue;
        }

        auto [v, id] = ke[u][viTriKe[u]++];

        // Chỉ bỏ qua đúng cạnh vừa đi xuống, vì có thể có nhiều cạnh cùng nối hai đỉnh.
        if (id == canhCha[u]) continue;

        if (vao[v]) {
            thapNhat[u] = min(thapNhat[u], vao[v]);
            continue;
        }

        vao[v] = thapNhat[v] = ++dem;
        canhCha[v] = id;
        sau[v] = sau[u] + 1;
        toTien[0][v] = u;
        nganXep.push_back(v);
        thuTu.push_back(v);
    }

    for (int v : thuTu) {
        // Cạnh từ cha xuống v là cầu khi cây con của v không có cạnh vòng lên trên v.
        if (v != 1) soCau[v] = soCau[toTien[0][v]] + (thapNhat[v] == vao[v]);

        for (int i = 1; i <= LOG; i++) toTien[i][v] = toTien[i - 1][toTien[i - 1][v]];
    }

    int k;
    cin >> k;

    while (k--) {
        int s, l;
        cin >> s >> l;

        cout << soCau[s] + soCau[l] - 2 * soCau[toTienChung(s, l)] << '\n';
    }

    return 0;
}
