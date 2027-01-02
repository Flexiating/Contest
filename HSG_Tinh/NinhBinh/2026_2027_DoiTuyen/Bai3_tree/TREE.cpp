// Gom giá trị trên cây - thứ tự Euler và tập đỉnh khác 0, O((N + Q) log N)
//
// Hai đỉnh trong cùng cây con cách nhau một khoảng chẵn khi độ sâu của chúng cùng tính chẵn lẻ. Chia các đỉnh có giá trị khác 0
// thành hai tập theo tính chẵn lẻ của độ sâu, mỗi tập sắp theo thứ tự Euler.
//
// Khi xử lí V, lấy lần lượt các đỉnh của tập nằm trong đoạn của cây con V, cộng vào V rồi xóa khỏi tập. Mỗi lần xử lí chỉ thêm lại
// nhiều nhất một đỉnh là V, nên tổng số lần xóa không quá N + Q.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;

    while (t--) {
        int n, q;
        cin >> n >> q;

        vector<long long> a(n + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];

        vector<vector<int>> ke(n + 1);
        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            ke[u].push_back(v);
            ke[v].push_back(u);
        }

        vector<int> vao(n + 1), soDinh(n + 1, 1), cha(n + 1, 0), chanLe(n + 1, 0), thuTu, nganXep = {1};
        while (!nganXep.empty()) {
            int u = nganXep.back();
            nganXep.pop_back();
            vao[u] = thuTu.size();
            thuTu.push_back(u);

            for (int v : ke[u]) {
                if (v == cha[u]) continue;
                cha[v] = u;
                chanLe[v] = 1 - chanLe[u];
                nganXep.push_back(v);
            }
        }
        for (int i = n - 1; i > 0; i--) soDinh[cha[thuTu[i]]] += soDinh[thuTu[i]];

        set<int> khacKhong[2];
        for (int u : thuTu) if (a[u] > 0) khacKhong[chanLe[u]].insert(khacKhong[chanLe[u]].end(), vao[u]);

        while (q--) {
            int v;
            cin >> v;

            set<int> &tap = khacKhong[chanLe[v]];
            long long tong = 0;

            auto it = tap.lower_bound(vao[v]);
            while (it != tap.end() && *it < vao[v] + soDinh[v]) {
                int x = thuTu[*it];
                tong += a[x];
                a[x] = 0;
                it = tap.erase(it);
            }

            a[v] = tong;
            if (tong > 0) tap.insert(vao[v]);
        }

        for (int i = 1; i <= n; i++) cout << a[i] << " \n"[i == n];
    }

    return 0;
}
