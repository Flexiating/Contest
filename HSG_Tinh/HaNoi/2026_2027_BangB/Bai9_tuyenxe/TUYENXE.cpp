// Tuyến xe - O((N + K + Q) log N)
//
// Đặt gốc cây ở trạm 1, đánh số các đỉnh theo thứ tự thăm để mỗi cây con
// là một đoạn số liên tiếp. Xét truy vấn (a, b):
//
//   - a là tổ tiên của b: cần một tuyến có một đầu trong cây con của b và
//     đỉnh cao nhất (LCA hai đầu) nằm ở a hoặc cao hơn a. Chỉ cần biết độ
//     sâu LCA nhỏ nhất của các tuyến có đầu trong cây con của b.
//
//   - Không có quan hệ tổ tiên: cần một tuyến có một đầu trong cây con của
//     a, đầu kia trong cây con của b. Coi mỗi tuyến là hai điểm
//     (so[s], so[t]) và (so[t], so[s]), ta đếm điểm trong hình chữ nhật.
//     Làm ngoại tuyến bằng cây Fenwick, mỗi truy vấn tách thành hai lần đếm.

#include <bits/stdc++.h>
using namespace std;

const int N = 300005;
const int LOG = 19;

int n, k, q;
vector<int> ke[N];
int cha[LOG][N], sau[N], vao[N], ra[N];
int caoNhat[N];                // độ sâu LCA nhỏ nhất theo cây con
int fenwick[N];

void duyetCay() {
    vector<int> thuTu, nganXep = {1};

    cha[0][1] = 1;

    while (!nganXep.empty()) {
        int u = nganXep.back();
        nganXep.pop_back();

        vao[u] = thuTu.size() + 1;
        thuTu.push_back(u);

        for (int v : ke[u]) {
            if (v == cha[0][u]) continue;

            cha[0][v] = u;
            sau[v] = sau[u] + 1;
            nganXep.push_back(v);
        }
    }

    for (int u = 1; u <= n; u++) ra[u] = vao[u];

    for (int i = n - 1; i > 0; i--) {
        int u = thuTu[i];
        ra[cha[0][u]] = max(ra[cha[0][u]], ra[u]);
    }

    for (int j = 1; j < LOG; j++) {
        for (int u = 1; u <= n; u++) cha[j][u] = cha[j - 1][cha[j - 1][u]];
    }
}

bool laToTien(int a, int b) {
    return vao[a] <= vao[b] && ra[b] <= ra[a];
}

int lca(int a, int b) {
    if (laToTien(a, b)) return a;

    for (int j = LOG - 1; j >= 0; j--) {
        if (!laToTien(cha[j][a], b)) a = cha[j][a];
    }

    return cha[0][a];
}

int demDen(int i) {
    int tong = 0;

    for (; i > 0; i -= i & -i) tong += fenwick[i];

    return tong;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k >> q;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;

        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    duyetCay();

    vector<vector<int>> diem(n + 1);

    fill(caoNhat, caoNhat + N, N);

    for (int i = 0; i < k; i++) {
        int s, t;
        cin >> s >> t;

        int dinh = sau[lca(s, t)];

        caoNhat[s] = min(caoNhat[s], dinh);
        caoNhat[t] = min(caoNhat[t], dinh);

        diem[vao[s]].push_back(vao[t]);
        diem[vao[t]].push_back(vao[s]);
    }

    // Gộp caoNhat từ con lên cha, theo thứ tự thăm ngược.
    vector<int> dinhThu(n + 1);
    for (int u = 1; u <= n; u++) dinhThu[vao[u]] = u;

    for (int i = n; i > 1; i--) {
        int u = dinhThu[i];
        caoNhat[cha[0][u]] = min(caoNhat[cha[0][u]], caoNhat[u]);
    }

    struct LanDem {
        int cauHoi, l, r, dau;
    };

    vector<vector<LanDem>> lanDem(n + 1);
    vector<long long> dem(q, 0);

    for (int i = 0; i < q; i++) {
        int a, b;
        cin >> a >> b;

        if (laToTien(b, a)) swap(a, b);

        if (laToTien(a, b)) {
            dem[i] = (caoNhat[b] <= sau[a]);
        } else {
            lanDem[ra[a]].push_back({i, vao[b], ra[b], +1});
            lanDem[vao[a] - 1].push_back({i, vao[b], ra[b], -1});
        }
    }

    for (int x = 1; x <= n; x++) {
        for (int y : diem[x]) {
            for (int i = y; i <= n; i += i & -i) fenwick[i]++;
        }

        for (auto &t : lanDem[x]) {
            dem[t.cauHoi] += t.dau * (demDen(t.r) - demDen(t.l - 1));
        }
    }

    for (int i = 0; i < q; i++) {
        cout << (dem[i] > 0 ? "YES\n" : "NO\n");
    }

    return 0;
}
