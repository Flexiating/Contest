// Lộ trình - cây rút gọn, O(n log n)
//
// Gọi L[k] là tập các thành phố có thể chọn ở bước k (L[1] = {1}, L[m] = {n}). Xét riêng từng
// chặng k -> k + 1: mỗi cặp (x, y) với x thuộc L[k], y thuộc L[k + 1] xuất hiện trong số lộ
// trình bằng tích kích thước các tập còn lại. Vậy
//     kết quả = tổng theo k của (tổng d(x, y)) * (tích |L[j]| với j khác k, k + 1).
//
// Tổng d(x, y) được tính trên cây rút gọn của L[k] hợp L[k + 1]. Mỗi cạnh của cây rút gọn dài w
// được đi qua bởi các cặp nằm ở hai phía của nó. Tổng kích thước các cây không quá 4n.

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> tap(m + 1);

    for (int i = 1; i <= n; i++) {
        int x;
        cin >> x;

        if (x == 1 ? i == 1 : x == m ? i == n : true) tap[x].push_back(i);
    }

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    // Duyệt cây theo chiều sâu, bang[0] ghi cha của từng đỉnh theo thứ tự duyệt để tìm LCA.
    vector<int> cha(n + 1, 0), sau(n + 1, 0), vao(n + 1, 0);
    vector<vector<int>> bang(1);
    vector<int> nganXep = {1};

    while (!nganXep.empty()) {
        int u = nganXep.back();
        nganXep.pop_back();

        vao[u] = bang[0].size();
        bang[0].push_back(cha[u]);

        for (int v : ke[u]) {
            if (v == cha[u]) continue;
            cha[v] = u;
            sau[v] = sau[u] + 1;
            nganXep.push_back(v);
        }
    }

    auto caoHon = [&](int x, int y) { return vao[x] < vao[y] ? x : y; };

    for (int k = 1; (1 << k) <= n; k++) {
        bang.push_back(bang[k - 1]);
        for (int i = 1; i + (1 << k) <= n; i++)
            bang[k][i] = caoHon(bang[k - 1][i], bang[k - 1][i + (1 << (k - 1))]);
    }

    auto lca = [&](int u, int v) {
        if (u == v) return u;

        int l = min(vao[u], vao[v]) + 1, r = max(vao[u], vao[v]);
        int k = __lg(r - l + 1);

        return caoHon(bang[k][l], bang[k][r - (1 << k) + 1]);
    };

    auto truoc = [&](int x, int y) { return vao[x] < vao[y]; };

    vector<long long> soA(n + 1, 0), soB(n + 1, 0);

    // Tổng khoảng cách giữa mọi đỉnh của A và mọi đỉnh của B.
    auto tongKhoangCach = [&](const vector<int> &a, const vector<int> &b) {
        vector<int> ds = a;
        ds.insert(ds.end(), b.begin(), b.end());
        sort(ds.begin(), ds.end(), truoc);

        size_t cu = ds.size();
        for (size_t i = 1; i < cu; i++) ds.push_back(lca(ds[i - 1], ds[i]));

        sort(ds.begin(), ds.end(), truoc);
        ds.erase(unique(ds.begin(), ds.end()), ds.end());

        for (int x : a) soA[x]++;
        for (int x : b) soB[x]++;

        long long tongA = a.size(), tongB = b.size(), kq = 0;

        // Trong thứ tự duyệt, cha của ds[i] trên cây rút gọn là lca(ds[i - 1], ds[i]).
        for (size_t i = ds.size() - 1; i >= 1; i--) {
            int v = ds[i], p = lca(ds[i - 1], v);

            long long cap = soA[v] * (tongB - soB[v]) + soB[v] * (tongA - soA[v]);
            kq = (kq + cap % MOD * (sau[v] - sau[p])) % MOD;

            soA[p] += soA[v];
            soB[p] += soB[v];
        }

        for (int x : ds) soA[x] = soB[x] = 0;

        return kq;
    };

    // dau[k] = |L[1]| * ... * |L[k]|, cuoi[k] = |L[k]| * ... * |L[m]|.
    vector<long long> dau(m + 2, 1), cuoi(m + 2, 1);
    for (int k = 1; k <= m; k++) dau[k] = dau[k - 1] * tap[k].size() % MOD;
    for (int k = m; k >= 1; k--) cuoi[k] = cuoi[k + 1] * tap[k].size() % MOD;

    long long dapAn = 0;

    for (int k = 1; k < m; k++) {
        long long soCach = dau[k - 1] * cuoi[k + 2] % MOD;
        dapAn = (dapAn + tongKhoangCach(tap[k], tap[k + 1]) * soCach) % MOD;
    }

    cout << dapAn << endl;

    return 0;
}
