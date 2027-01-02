// Du lịch trên cây - phân rã nặng nhẹ và cây phân đoạn đếm kỉ lục, O(log^3 n) cho mỗi câu hỏi
//
// Đi dọc đường với giá trị lớn nhất hiện có là M, một địa điểm là điểm dừng nếu giá trị của nó không nhỏ hơn M.
//
// Mỗi nút của cây phân đoạn lưu giá trị lớn nhất và số điểm dừng của nửa đi sau khi đã đi hết nửa đi trước, cho cả hai chiều đi.
// Hàm đếm với M cho trước: nếu nửa đi trước có giá trị lớn nhất nhỏ hơn M thì bỏ qua nửa đó, ngược lại nửa đi sau có số điểm dừng
// đã lưu sẵn và chỉ cần đi vào nửa đi trước. Mỗi lần đếm đi xuống một nhánh nên mất O(log n).
//
// Đường từ u tới v được tách thành phần đi lên và phần đi xuống trên các chuỗi nặng.

#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<int> giaTri, lonNhat;
vector<int> demXuoi, demNguoc;   // số điểm dừng của nửa đi sau, khi đi theo chỉ số tăng và giảm

int demDung(int nut, int l, int r, int nguong, bool xuoi) {
    if (lonNhat[nut] < nguong) return 0;
    if (l == r) return 1;

    int giua = (l + r) / 2;
    int truoc = xuoi ? 2 * nut : 2 * nut + 1, sau = truoc ^ 1;
    int lTruoc = xuoi ? l : giua + 1, rTruoc = xuoi ? giua : r;
    int lSau = xuoi ? giua + 1 : l, rSau = xuoi ? r : giua;

    if (lonNhat[truoc] < nguong) return demDung(sau, lSau, rSau, nguong, xuoi);
    return demDung(truoc, lTruoc, rTruoc, nguong, xuoi) + (xuoi ? demXuoi[nut] : demNguoc[nut]);
}

void gop(int nut, int l, int r) {
    int giua = (l + r) / 2;
    lonNhat[nut] = max(lonNhat[2 * nut], lonNhat[2 * nut + 1]);
    demXuoi[nut] = demDung(2 * nut + 1, giua + 1, r, lonNhat[2 * nut], true);
    demNguoc[nut] = demDung(2 * nut, l, giua, lonNhat[2 * nut + 1], false);
}

void dung(int nut, int l, int r) {
    if (l == r) {
        lonNhat[nut] = giaTri[l];
        return;
    }
    int giua = (l + r) / 2;
    dung(2 * nut, l, giua);
    dung(2 * nut + 1, giua + 1, r);
    gop(nut, l, r);
}

void sua(int nut, int l, int r, int viTri, int x) {
    if (l == r) {
        lonNhat[nut] = x;
        return;
    }
    int giua = (l + r) / 2;
    if (viTri <= giua) sua(2 * nut, l, giua, viTri, x);
    else sua(2 * nut + 1, giua + 1, r, viTri, x);
    gop(nut, l, r);
}

// Đi qua các vị trí [a, b] theo chiều đã cho, cập nhật ngưỡng và số điểm dừng.
void di(int nut, int l, int r, int a, int b, bool xuoi, int &nguong, int &dem) {
    if (b < l || r < a) return;
    if (a <= l && r <= b) {
        dem += demDung(nut, l, r, nguong, xuoi);
        nguong = max(nguong, lonNhat[nut]);
        return;
    }

    int giua = (l + r) / 2;
    if (xuoi) {
        di(2 * nut, l, giua, a, b, xuoi, nguong, dem);
        di(2 * nut + 1, giua + 1, r, a, b, xuoi, nguong, dem);
    } else {
        di(2 * nut + 1, giua + 1, r, a, b, xuoi, nguong, dem);
        di(2 * nut, l, giua, a, b, xuoi, nguong, dem);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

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

    vector<int> cha(n + 1, 0), sau(n + 1, 0), soDinh(n + 1, 1), nang(n + 1, 0), thuTu = {1};
    for (int i = 0; i < (int)thuTu.size(); i++) {
        int u = thuTu[i];
        for (int v : ke[u]) {
            if (v == cha[u]) continue;
            cha[v] = u;
            sau[v] = sau[u] + 1;
            thuTu.push_back(v);
        }
    }
    for (int i = n - 1; i > 0; i--) {
        int v = thuTu[i], u = cha[v];
        soDinh[u] += soDinh[v];
        if (nang[u] == 0 || soDinh[v] > soDinh[nang[u]]) nang[u] = v;
    }

    vector<int> dau(n + 1, 0), viTri(n + 1);
    giaTri.resize(n);
    int dem = 0;
    for (int u : thuTu) {
        if (u != 1 && nang[cha[u]] == u) continue;
        for (int v = u; v != 0; v = nang[v]) {
            dau[v] = u;
            viTri[v] = dem;
            giaTri[dem++] = a[v];
        }
    }

    lonNhat.resize(4 * n);
    demXuoi.resize(4 * n);
    demNguoc.resize(4 * n);
    dung(1, 0, n - 1);

    while (q--) {
        int loai, u, v;
        cin >> loai >> u >> v;

        if (loai == 1) {
            sua(1, 0, n - 1, viTri[u], v);
            continue;
        }

        int nguong = 0, soDung = 0;
        vector<pair<int, int>> xuong;   // các đoạn đi xuống, đoạn gần v nhất đứng trước
        while (dau[u] != dau[v]) {
            if (sau[dau[u]] >= sau[dau[v]]) {
                di(1, 0, n - 1, viTri[dau[u]], viTri[u], false, nguong, soDung);
                u = cha[dau[u]];
            } else {
                xuong.push_back({viTri[dau[v]], viTri[v]});
                v = cha[dau[v]];
            }
        }

        if (sau[u] >= sau[v]) di(1, 0, n - 1, viTri[v], viTri[u], false, nguong, soDung);
        else di(1, 0, n - 1, viTri[u], viTri[v], true, nguong, soDung);

        for (int i = (int)xuong.size() - 1; i >= 0; i--) {
            di(1, 0, n - 1, xuong[i].first, xuong[i].second, true, nguong, soDung);
        }

        cout << soDung << '\n';
    }

    return 0;
}
