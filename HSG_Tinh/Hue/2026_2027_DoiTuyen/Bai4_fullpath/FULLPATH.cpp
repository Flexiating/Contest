// Hành trình đầy đủ - phân rã trọng tâm và băm, O(N log N)
//
// Gán cho mỗi loại nhãn một số ngẫu nhiên 64 bit. Một tập cạnh có đủ M loại, mỗi loại đúng
// một lần, khi và chỉ khi tổng các số của nó bằng tổng của cả M loại (xác suất nhầm rất nhỏ).
//
// Phân rã trọng tâm: với trọng tâm c, mỗi đỉnh v có tổng g[v] trên đường từ c tới v. Cần đếm số
// cặp u, v thuộc hai nhánh khác nhau mà g[u] + g[v] = tổng cả M loại. Duyệt từng nhánh: hỏi
// bảng băm trước, rồi mới thêm nhánh đó vào bảng.

#include <bits/stdc++.h>
using namespace std;

typedef unsigned long long ull;

// Bảng băm đơn giản: nhớ số lần xuất hiện của từng khoá, xoá nhanh bằng số hiệu lượt.
struct BangBam {
    static const int CO = 1 << 18;
    vector<ull> khoa = vector<ull>(CO);
    vector<int> luot = vector<int>(CO, 0), soLan = vector<int>(CO);
    int luotNay = 0;

    int viTri(ull k) const {
        int i = k >> 46;
        while (luot[i] == luotNay && khoa[i] != k) i = (i + 1) & (CO - 1);
        return i;
    }

    void xoaHet() { luotNay++; }

    void them(ull k) {
        int i = viTri(k);

        if (luot[i] != luotNay) {
            luot[i] = luotNay;
            khoa[i] = k;
            soLan[i] = 0;
        }

        soLan[i]++;
    }

    int dem(ull k) const {
        int i = viTri(k);
        return luot[i] == luotNay ? soLan[i] : 0;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    mt19937_64 ngauNhien(chrono::steady_clock::now().time_since_epoch().count());
    vector<ull> so(m + 1);
    ull tatCa = 0;

    for (int c = 1; c <= m; c++) {
        so[c] = ngauNhien();
        tatCa += so[c];
    }

    vector<vector<pair<int, ull>>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v, c;
        cin >> u >> v >> c;
        ke[u].push_back({v, so[c]});
        ke[v].push_back({u, so[c]});
    }

    vector<bool> daXoa(n + 1, false);
    vector<int> cha(n + 1), co(n + 1);
    vector<ull> g(n + 1);
    BangBam bang;
    long long dapAn = 0;

    // Liệt kê các đỉnh của nhánh chứa goc, không đi qua đỉnh truoc.
    auto duyet = [&](int goc, int truoc) {
        vector<int> ds = {goc};
        cha[goc] = truoc;

        for (size_t i = 0; i < ds.size(); i++) {
            int u = ds[i];

            for (auto [v, x] : ke[u]) {
                if (v == cha[u] || daXoa[v]) continue;

                cha[v] = u;
                g[v] = g[u] + x;
                ds.push_back(v);
            }
        }

        return ds;
    };

    vector<int> nganXep = {1};

    while (!nganXep.empty()) {
        int goc = nganXep.back();
        nganXep.pop_back();

        // Tìm trọng tâm.
        vector<int> ds = duyet(goc, 0);
        int c = goc;

        for (int i = (int)ds.size() - 1; i >= 0; i--) {
            int u = ds[i];
            co[u] = 1;

            for (auto [v, x] : ke[u])
                if (v != cha[u] && !daXoa[v]) co[u] += co[v];

            if (co[u] * 2 >= (int)ds.size()) {
                c = u;
                break;
            }
        }

        // Đếm các đường đi qua trọng tâm.
        daXoa[c] = true;
        bang.xoaHet();
        bang.them(0);

        for (auto [v, x] : ke[c]) {
            if (daXoa[v]) continue;

            g[v] = x;
            vector<int> nhanh = duyet(v, c);

            for (int u : nhanh) dapAn += bang.dem(tatCa - g[u]);
            for (int u : nhanh) bang.them(g[u]);

            nganXep.push_back(v);
        }
    }

    cout << dapAn << endl;

    return 0;
}
