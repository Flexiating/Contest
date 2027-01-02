// Đường đi giao nhau trên cây - cộng dồn trên đường tới gốc, O((n + q) log n)
//
// Gọi P là đường đi từ u tới v. Một đường chỉ chung với P đúng đỉnh w khi nó đi qua w và
// không dùng nhánh nào chứa các đỉnh khác của P. Bỏ các nhánh đó đi, giả sử w còn các nhánh
// có kích thước s1, s2, ... với tổng S và tổng bình phương B. Số đường đi qua w là
//     1 + S + (S^2 - B) / 2
// (đứng yên tại w; từ w tới một đỉnh khác; nối hai đỉnh ở hai nhánh khác nhau).
//
// Phần lớn các đỉnh của P chỉ bị bỏ hai nhánh: nhánh về phía cha và nhánh về một con c. Giá
// trị này chỉ phụ thuộc c, nên cộng dồn được từ gốc xuống. Hai đầu u, v và tổ tiên chung gần
// nhất được tính riêng.

#include <bits/stdc++.h>
using namespace std;

const int N = 100005, LOG = 17;

int n, q;
vector<int> ke[N];
int toTien[LOG + 1][N], sau[N];
long long kichThuoc[N], binhPhuong[N];    // binhPhuong: tổng bình phương kích thước các nhánh con
long long congDon[N];

long long soDuong(long long s, long long b) { return 1 + s + (s * s - b) / 2; }

long long bp(long long x) { return x * x; }

// Số đường qua w khi bỏ nhánh cha và nhánh con c (c = 0 nếu không bỏ nhánh con nào).
long long boCha(int w, int c) {
    return soDuong(kichThuoc[w] - 1 - kichThuoc[c], binhPhuong[w] - bp(kichThuoc[c]));
}

// Số đường qua w khi giữ nhánh cha, bỏ hai nhánh con a và b.
long long giuCha(int w, int a, int b) {
    long long s = n - 1 - kichThuoc[a] - kichThuoc[b];
    long long tong = binhPhuong[w] + bp(n - kichThuoc[w]);

    return soDuong(s, tong - bp(kichThuoc[a]) - bp(kichThuoc[b]));
}

int nhay(int u, int buoc) {
    for (int i = 0; i <= LOG; i++)
        if (buoc >> i & 1) u = toTien[i][u];

    return u;
}

int toTienChung(int u, int v) {
    if (sau[u] < sau[v]) swap(u, v);

    u = nhay(u, sau[u] - sau[v]);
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

    int t;
    cin >> t;

    while (t--) {
        cin >> n >> q;

        for (int i = 1; i <= n; i++) ke[i].clear();

        for (int i = 1; i < n; i++) {
            int u, v;
            cin >> u >> v;
            ke[u].push_back(v);
            ke[v].push_back(u);
        }

        vector<int> thuTu = {1};
        toTien[0][1] = 0;
        sau[1] = 0;

        for (int i = 0; i < (int)thuTu.size(); i++) {
            int u = thuTu[i];
            kichThuoc[u] = 1;
            binhPhuong[u] = 0;

            for (int v : ke[u]) {
                if (v == toTien[0][u]) continue;

                toTien[0][v] = u;
                sau[v] = sau[u] + 1;
                thuTu.push_back(v);
            }
        }

        for (int i = n - 1; i > 0; i--) {
            int v = thuTu[i], cha = toTien[0][v];
            kichThuoc[cha] += kichThuoc[v];
            binhPhuong[cha] += bp(kichThuoc[v]);
        }

        // congDon[v]: tổng boCha(cha(x), x) với x trên đường từ v lên tới con của gốc.
        congDon[1] = 0;

        for (int v : thuTu) {
            for (int i = 1; i <= LOG; i++) toTien[i][v] = toTien[i - 1][toTien[i - 1][v]];
            if (v != 1) congDon[v] = congDon[toTien[0][v]] + boCha(toTien[0][v], v);
        }

        while (q--) {
            int u, v;
            cin >> u >> v;

            int w = toTienChung(u, v);
            long long kq = 0;
            int conU = 0, conV = 0;    // con của w nằm trên đường tới u và tới v

            if (u != w) {
                conU = nhay(u, sau[u] - sau[w] - 1);
                kq += boCha(u, 0) + congDon[u] - congDon[conU];
            }

            if (v != w) {
                conV = nhay(v, sau[v] - sau[w] - 1);
                kq += boCha(v, 0) + congDon[v] - congDon[conV];
            }

            cout << kq + giuCha(w, conU, conV) << '\n';
        }
    }

    return 0;
}
