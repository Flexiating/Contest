// Thu hoạch - thứ tự Euler, cây Fenwick cộng đoạn và tính tổng đoạn, O((n + q) log n)
//
// Duyệt cây để mỗi cây con thành một đoạn liên tiếp. Cộng x vào đoạn [l, r] được lưu bằng hai cây Fenwick: nếu h là mảng hiệu thì
// tổng của i phần tử đầu là (i + 1) * (tổng h_j) - (tổng j * h_j) với j <= i.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<vector<int>> ke(n + 1);
    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> vao(n + 1), soDinh(n + 1, 1), cha(n + 1, 0), thuTu, nganXep = {1};
    vector<long long> tongDau(n + 1, 0);
    while (!nganXep.empty()) {
        int u = nganXep.back();
        nganXep.pop_back();

        thuTu.push_back(u);
        vao[u] = thuTu.size();
        tongDau[vao[u]] = tongDau[vao[u] - 1] + a[u];

        for (int v : ke[u]) {
            if (v == cha[u]) continue;
            cha[v] = u;
            nganXep.push_back(v);
        }
    }
    for (int i = n - 1; i > 0; i--) soDinh[cha[thuTu[i]]] += soDinh[thuTu[i]];

    vector<long long> cayHieu(n + 2, 0), cayTich(n + 2, 0);
    auto them = [&](int viTri, long long x) {
        for (int i = viTri; i <= n; i += i & -i) {
            cayHieu[i] += x;
            cayTich[i] += x * viTri;
        }
    };
    auto tong = [&](int viTri) {
        long long hieu = 0, tich = 0;
        for (int i = viTri; i > 0; i -= i & -i) {
            hieu += cayHieu[i];
            tich += cayTich[i];
        }
        return tongDau[viTri] + (viTri + 1) * hieu - tich;
    };

    while (q--) {
        int loai, u;
        cin >> loai >> u;

        int l = vao[u], r = vao[u] + soDinh[u] - 1;
        if (loai == 1) {
            int x;
            cin >> x;
            them(l, x);
            them(r + 1, -x);
        } else {
            cout << tong(r) - tong(l - 1) << '\n';
        }
    }

    return 0;
}
