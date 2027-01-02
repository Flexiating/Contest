// Mê cung một chiều - chu trình, phân rã cây và xử lí ngoại tuyến, O((n + q) log^2 n)
//
// Mỗi thành phần của đồ thị gồm một chu trình, mỗi đỉnh trên chu trình là gốc của một cây. Gọi sau[u] là số bước từ u tới gốc
// goc[u] của cây chứa u, và viTri[g] là thứ tự của g trên chu trình.
//
//   - Loại 1: nếu u, v cùng cây và cùng độ sâu thì gặp nhau ở tổ tiên chung gần nhất. Nếu không, chỉ có thể gặp nhau khi cả
//     hai đã vào chu trình, tức là sau đúng max(sau[u], sau[v]) bước.
//   - Loại 2: nhảy trên cây bằng phân rã nặng nhẹ, trên chu trình bằng chia lấy dư; thời gian lấy từ tổng cộng dồn.
//   - Loại 3: tách thành phần trên cây và phần trên chu trình, lấy giá trị lớn nhất bằng cây phân đoạn.
//   - Loại 4: x đi tới v trong k bước. Xếp các đỉnh theo thứ tự cây của từng gốc trên chu trình. Khi đó điều kiện trở thành
//     sau[x] - viTri[goc[x]] không quá một ngưỡng, xét trên không quá hai đoạn liên tiếp. Đọc hết truy vấn rồi đếm bằng cây
//     Fenwick theo ngưỡng tăng dần.
//   - Loại 5: cập nhật hai cây phân đoạn.

#include <bits/stdc++.h>
using namespace std;

struct CayMax {
    int la = 1;
    vector<long long> t;

    void khoiTao(int n) {
        while (la < n) la *= 2;
        t.assign(2 * la, -1);
    }

    void gan(int i, long long x) {
        t[i += la] = x;
        for (i /= 2; i >= 1; i /= 2) t[i] = max(t[2 * i], t[2 * i + 1]);
    }

    // Giá trị lớn nhất trên đoạn [l, r).
    long long layMax(int l, int r) {
        long long kq = -1;
        for (l += la, r += la; l < r; l /= 2, r /= 2) {
            if (l & 1) kq = max(kq, t[l++]);
            if (r & 1) kq = max(kq, t[--r]);
        }
        return kq;
    }
};

int n, q;
vector<int> f, a, goc, sau, viTri, daiChuTrinh, dauChuTrinh, nang, dinhChuoi, vao, ra, dinhTai, thuTuChuTrinh;
vector<long long> w, toiGoc, congDon;   // toiGoc[u]: thời gian từ u tới gốc; congDon: theo thứ tự chu trình
vector<vector<int>> con;

// Đi k bước trên cây từ u (k <= sau[u]).
int leoCay(int u, int k) {
    while (k > 0 || u != dinhChuoi[u]) {
        int buoc = vao[u] - vao[dinhChuoi[u]];
        if (k <= buoc) return dinhTai[vao[u] - k];

        k -= buoc + 1;
        u = f[dinhChuoi[u]];
    }
    return u;
}

int toTienChung(int u, int v) {
    while (dinhChuoi[u] != dinhChuoi[v]) {
        if (sau[dinhChuoi[u]] < sau[dinhChuoi[v]]) swap(u, v);
        u = f[dinhChuoi[u]];
    }
    return sau[u] < sau[v] ? u : v;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;
    f.resize(n), a.resize(n), w.resize(n);
    for (int &x : f) cin >> x, x--;
    for (long long &x : w) cin >> x;
    for (int &x : a) cin >> x;

    con.resize(n);
    goc.assign(n, -1), sau.assign(n, 0), viTri.assign(n, 0);
    daiChuTrinh.assign(n, 0), dauChuTrinh.assign(n, 0);
    nang.assign(n, -1), dinhChuoi.assign(n, 0), vao.assign(n, 0), ra.assign(n, 0), dinhTai.assign(n, 0);
    toiGoc.assign(n, 0);

    // Tìm các chu trình.
    vector<int> trangThai(n, 0);
    congDon.push_back(0);
    for (int i = 0; i < n; i++) {
        int u = i;
        while (trangThai[u] == 0) {
            trangThai[u] = i + 1;
            u = f[u];
        }
        if (trangThai[u] != i + 1 || goc[u] != -1) continue;

        int dau = thuTuChuTrinh.size();
        for (int v = u; goc[v] == -1; v = f[v]) {
            goc[v] = v;
            viTri[v] = thuTuChuTrinh.size() - dau;
            dauChuTrinh[v] = dau;
            thuTuChuTrinh.push_back(v);
            congDon.push_back(congDon.back() + w[v]);
        }

        int dai = thuTuChuTrinh.size() - dau;
        for (int j = dau; j < dau + dai; j++) daiChuTrinh[thuTuChuTrinh[j]] = dai;
    }

    for (int u = 0; u < n; u++) if (goc[u] != u) con[f[u]].push_back(u);

    // Duyệt từng cây: độ sâu, kích thước, con nặng.
    vector<int> duyet, soDinh(n, 1);
    for (int g : thuTuChuTrinh) {
        size_t i = duyet.size();
        duyet.push_back(g);
        for (; i < duyet.size(); i++) {
            int u = duyet[i];
            for (int v : con[u]) {
                goc[v] = g;
                sau[v] = sau[u] + 1;
                toiGoc[v] = toiGoc[u] + w[v];
                duyet.push_back(v);
            }
        }
    }
    for (int i = n - 1; i >= 0; i--) {
        int u = duyet[i];
        if (goc[u] == u) continue;

        int cha = f[u];
        soDinh[cha] += soDinh[u];
        if (nang[cha] == -1 || soDinh[u] > soDinh[nang[cha]]) nang[cha] = u;
    }

    // Đánh số: mỗi cây, mỗi cây con và mỗi chuỗi nặng là một đoạn liên tiếp.
    int dem = 0;
    for (int u : duyet) {
        if (goc[u] == u) {
            vao[u] = dem;
            dem += soDinh[u];
            dinhChuoi[u] = u;
        }

        ra[u] = vao[u] + soDinh[u];
        dinhTai[vao[u]] = u;

        int viTriCon = vao[u] + 1;
        if (nang[u] != -1) {
            vao[nang[u]] = viTriCon;
            dinhChuoi[nang[u]] = dinhChuoi[u];
            viTriCon += soDinh[nang[u]];
        }
        for (int v : con[u]) {
            if (v == nang[u]) continue;
            vao[v] = viTriCon;
            dinhChuoi[v] = v;
            viTriCon += soDinh[v];
        }
    }

    CayMax tren, vong;
    tren.khoiTao(n);
    vong.khoiTao(n);

    auto ganThuong = [&](int u, int x) {
        tren.gan(vao[u], x);
        if (goc[u] == u) vong.gan(dauChuTrinh[u] + viTri[u], x);
    };
    for (int u = 0; u < n; u++) ganThuong(u, a[u]);

    struct CauDem {
        int nguong, l, r, id;
    };
    vector<CauDem> cauDem;
    vector<string> ketQua(q);
    vector<int> soDem(q, -1);

    for (int id = 0; id < q; id++) {
        int loai, x, y;
        cin >> loai >> x >> y;
        x--;

        if (loai == 1) {
            int v = y - 1, buoc = -1;

            if (goc[x] == goc[v] && sau[x] == sau[v]) {
                buoc = sau[x] - sau[toTienChung(x, v)];
            } else if (dauChuTrinh[goc[x]] == dauChuTrinh[goc[v]]) {
                int t = max(sau[x], sau[v]), dai = daiChuTrinh[goc[x]];
                int p1 = (viTri[goc[x]] + (t - sau[x])) % dai, p2 = (viTri[goc[v]] + (t - sau[v])) % dai;
                if (p1 == p2) buoc = t;
            }

            ketQua[id] = to_string(buoc);
        } else if (loai == 2) {
            int k = y, u = x;
            long long thoiGian = 0;

            if (k <= sau[u]) {
                int v = leoCay(u, k);
                thoiGian = toiGoc[u] - toiGoc[v];
                u = v;
            } else {
                k -= sau[u];
                thoiGian = toiGoc[u];
                u = goc[u];

                int dau = dauChuTrinh[u], dai = daiChuTrinh[u], p = viTri[u];
                thoiGian += (congDon[dau + dai] - congDon[dau]) * (k / dai);
                k %= dai;

                int dich = p + k;
                if (dich < dai) {
                    thoiGian += congDon[dau + dich] - congDon[dau + p];
                } else {
                    dich -= dai;
                    thoiGian += congDon[dau + dai] - congDon[dau + p] + congDon[dau + dich] - congDon[dau];
                }
                u = thuTuChuTrinh[dau + dich];
            }

            ketQua[id] = to_string(u + 1) + " " + to_string(thoiGian);
        } else if (loai == 3) {
            int k = y, u = x;
            long long lonNhat = -1;

            // Phần trên cây, không tính gốc.
            int conLai = min(k, sau[u]);
            k -= conLai;
            int g = goc[u];
            while (conLai > 0) {
                int lay = min(conLai, vao[u] - vao[dinhChuoi[u]] + 1);
                lonNhat = max(lonNhat, tren.layMax(vao[u] - lay + 1, vao[u] + 1));
                conLai -= lay;
                u = f[dinhChuoi[u]];
            }

            if (k > 0) {
                int dau = dauChuTrinh[g], dai = daiChuTrinh[g], p = viTri[g];
                k = min(k, dai);

                int het = min(dai, p + k);
                lonNhat = max(lonNhat, vong.layMax(dau + p, dau + het));
                lonNhat = max(lonNhat, vong.layMax(dau, dau + k - (het - p)));
            }

            ketQua[id] = to_string(lonNhat);
        } else if (loai == 4) {
            int v = x, k = y, g = goc[v];
            soDem[id] = 0;

            if (g != v) {
                cauDem.push_back({sau[v] + min(k, n) - viTri[g], vao[v], ra[v], id});
            } else {
                int dau = dauChuTrinh[v], dai = daiChuTrinh[v], p = viTri[v];
                int dauDoan = vao[thuTuChuTrinh[dau]], cuoiDoan = ra[thuTuChuTrinh[dau + dai - 1]];

                k = min(k, 2 * n);
                cauDem.push_back({k - p, dauDoan, ra[v], id});
                cauDem.push_back({k - p - dai, ra[v], cuoiDoan, id});
            }
        } else {
            ganThuong(x, y);
        }
    }

    // Đếm số đỉnh trong đoạn có sau - viTri(gốc) không quá ngưỡng.
    vector<int> theoGiaTri(n);
    iota(theoGiaTri.begin(), theoGiaTri.end(), 0);
    auto giaTri = [&](int u) { return sau[u] - viTri[goc[u]]; };
    sort(theoGiaTri.begin(), theoGiaTri.end(), [&](int u, int v) { return giaTri(u) < giaTri(v); });
    sort(cauDem.begin(), cauDem.end(), [](const CauDem &x, const CauDem &y) { return x.nguong < y.nguong; });

    vector<int> bit(n + 1, 0);
    auto demTruoc = [&](int i) {
        int s = 0;
        for (; i > 0; i -= i & -i) s += bit[i];
        return s;
    };

    size_t daThem = 0;
    for (const CauDem &c : cauDem) {
        while (daThem < theoGiaTri.size() && giaTri(theoGiaTri[daThem]) <= c.nguong) {
            for (int i = vao[theoGiaTri[daThem]] + 1; i <= n; i += i & -i) bit[i]++;
            daThem++;
        }
        soDem[c.id] += demTruoc(c.r) - demTruoc(c.l);
    }

    for (int id = 0; id < q; id++) {
        if (soDem[id] >= 0) cout << soDem[id] << '\n';
        else if (!ketQua[id].empty()) cout << ketQua[id] << '\n';
    }

    return 0;
}
