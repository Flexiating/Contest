// Đồng bộ TEMIS - thứ tự Euler và cây phân đoạn, O((N + Q) log N)
//
// Duyệt cây từ máy 1 và đánh số các máy theo thứ tự thăm, khi đó mỗi cây con là một đoạn liên tiếp. Cây phân đoạn lưu giá trị
// lớn nhất, hỗ trợ đổi một giá trị và hỏi một đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> w(n + 1);
    for (int i = 1; i <= n; i++) cin >> w[i];

    vector<vector<int>> ke(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    // Duyệt theo ngăn xếp: máy được lấy ra thứ i nhận số i, cây con của nó chiếm soMay[u] số liên tiếp.
    vector<int> vao(n + 1), cha(n + 1, 0), soMay(n + 1, 1), thuTu, nganXep = {1};
    while (!nganXep.empty()) {
        int u = nganXep.back();
        nganXep.pop_back();

        vao[u] = thuTu.size();
        thuTu.push_back(u);

        for (int v : ke[u]) {
            if (v == cha[u]) continue;
            cha[v] = u;
            nganXep.push_back(v);
        }
    }
    for (int i = n - 1; i > 0; i--) soMay[cha[thuTu[i]]] += soMay[thuTu[i]];

    vector<int> cay(2 * n);
    for (int i = 0; i < n; i++) cay[n + i] = w[thuTu[i]];
    for (int i = n - 1; i >= 1; i--) cay[i] = max(cay[2 * i], cay[2 * i + 1]);

    while (q--) {
        int loai, u;
        cin >> loai >> u;

        if (loai == 1) {
            int x;
            cin >> x;

            int i = vao[u] + n;
            cay[i] = x;
            for (i /= 2; i >= 1; i /= 2) cay[i] = max(cay[2 * i], cay[2 * i + 1]);
        } else {
            int ketQua = 0;
            for (int l = vao[u] + n, r = l + soMay[u]; l < r; l /= 2, r /= 2) {
                if (l & 1) ketQua = max(ketQua, cay[l++]);
                if (r & 1) ketQua = max(ketQua, cay[--r]);
            }
            cout << ketQua << '\n';
        }
    }

    return 0;
}
