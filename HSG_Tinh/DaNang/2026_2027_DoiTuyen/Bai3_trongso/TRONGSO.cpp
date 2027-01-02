// Tổng trọng số - phân rã cây thành các đường nặng, cây phân đoạn, O(m log^2 n)
//
// Gắn mỗi cạnh vào đỉnh nằm dưới của nó. Phân rã cây để mỗi đường đi gồm O(log n) đoạn
// liên tiếp trên một mảng. Cây phân đoạn giữ tổng của từng đoạn và cờ đổi dấu.

#include <bits/stdc++.h>
using namespace std;

const int N = 20005;

int n;
vector<pair<int, int>> ke[N];
int cha[N], sau[N], conNang[N], dau[N], viTri[N], duoi[N];
long long trongSo[N], tong[4 * N];
bool dao[4 * N];

void doiDau(int nut) {
    tong[nut] = -tong[nut];
    dao[nut] = !dao[nut];
}

void dayXuong(int nut) {
    if (!dao[nut]) return;

    doiDau(2 * nut);
    doiDau(2 * nut + 1);
    dao[nut] = false;
}

void datGiaTri(int nut, int l, int r, int p, long long x) {
    if (l == r) {
        tong[nut] = x;
        dao[nut] = false;
        return;
    }

    dayXuong(nut);
    int giua = (l + r) / 2;

    if (p <= giua)
        datGiaTri(2 * nut, l, giua, p, x);
    else
        datGiaTri(2 * nut + 1, giua + 1, r, p, x);

    tong[nut] = tong[2 * nut] + tong[2 * nut + 1];
}

void doiDauDoan(int nut, int l, int r, int a, int b) {
    if (b < l || r < a) return;

    if (a <= l && r <= b) {
        doiDau(nut);
        return;
    }

    dayXuong(nut);
    int giua = (l + r) / 2;

    doiDauDoan(2 * nut, l, giua, a, b);
    doiDauDoan(2 * nut + 1, giua + 1, r, a, b);

    tong[nut] = tong[2 * nut] + tong[2 * nut + 1];
}

long long tinhTong(int nut, int l, int r, int a, int b) {
    if (b < l || r < a) return 0;
    if (a <= l && r <= b) return tong[nut];

    dayXuong(nut);
    int giua = (l + r) / 2;

    return tinhTong(2 * nut, l, giua, a, b) + tinhTong(2 * nut + 1, giua + 1, r, a, b);
}

// Gọi xuLy(a, b) cho từng đoạn liên tiếp trên đường đi từ u tới v.
template <class Ham>
void duyetDuongDi(int u, int v, Ham xuLy) {
    while (dau[u] != dau[v]) {
        if (sau[dau[u]] < sau[dau[v]]) swap(u, v);

        xuLy(viTri[dau[u]], viTri[u]);
        u = cha[dau[u]];
    }

    if (sau[u] > sau[v]) swap(u, v);

    // Đỉnh u là tổ tiên chung, cạnh gắn với nó không thuộc đường đi.
    if (u != v) xuLy(viTri[u] + 1, viTri[v]);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    vector<array<int, 3>> canh(n);

    for (int i = 1; i < n; i++) {
        cin >> canh[i][0] >> canh[i][1] >> canh[i][2];
        ke[canh[i][0]].push_back({canh[i][1], i});
        ke[canh[i][1]].push_back({canh[i][0], i});
    }

    // Duyệt theo chiều rộng để có thứ tự cha trước con.
    vector<int> thuTu = {0};
    cha[0] = -1;

    for (int i = 0; i < (int)thuTu.size(); i++) {
        int u = thuTu[i];

        for (auto [v, id] : ke[u]) {
            if (v == cha[u]) continue;

            cha[v] = u;
            sau[v] = sau[u] + 1;
            duoi[id] = v;
            trongSo[v] = canh[id][2];
            thuTu.push_back(v);
        }
    }

    // Con nặng là con có cây con lớn nhất.
    vector<int> kichThuoc(n, 1);
    fill(conNang, conNang + n, -1);

    for (int i = n - 1; i > 0; i--) {
        int v = thuTu[i], u = cha[v];
        kichThuoc[u] += kichThuoc[v];

        if (conNang[u] < 0 || kichThuoc[v] > kichThuoc[conNang[u]]) conNang[u] = v;
    }

    int dem = 0;

    for (int u : thuTu) {
        if (cha[u] >= 0 && conNang[cha[u]] == u) continue;

        // u mở đầu một đường nặng mới.
        for (int v = u; v >= 0; v = conNang[v]) {
            dau[v] = u;
            viTri[v] = dem++;
        }
    }

    for (int v = 0; v < n; v++) datGiaTri(1, 0, n - 1, viTri[v], trongSo[v]);

    int m;
    cin >> m;

    while (m--) {
        string loai;
        int a, b;
        cin >> loai >> a >> b;

        if (loai == "C") {
            datGiaTri(1, 0, n - 1, viTri[duoi[a]], b);
        } else if (loai == "N") {
            duyetDuongDi(a, b, [&](int l, int r) { doiDauDoan(1, 0, n - 1, l, r); });
        } else {
            long long kq = 0;
            duyetDuongDi(a, b, [&](int l, int r) { kq += tinhTong(1, 0, n - 1, l, r); });
            cout << kq << '\n';
        }
    }

    return 0;
}
