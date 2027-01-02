// Sự cố trạm - cây DFS, đỉnh khớp và cây phân đoạn bền vững, O((n + m + q) log n)
//
// Dựng cây DFS. Khi xóa đỉnh w, mỗi con c của w có low[c] >= vao[w] bị tách riêng: cây con của c thành một thành phần. Mọi
// đỉnh còn lại (trừ w) tạo thành một thành phần nữa.
//
// Xếp các con bị tách của w đứng liền nhau trong thứ tự Euler. Khi đó:
//   - thành phần là cây con của c: một đoạn liên tiếp trong thứ tự Euler;
//   - thành phần còn lại: tất cả các đỉnh, bỏ đi một đoạn liên tiếp (các con bị tách) và bỏ w.
//
// Nhãn nhỏ thứ k của các đỉnh trong một đoạn Euler lấy từ cây phân đoạn bền vững; phần bù chỉ là phép trừ số đếm.

#include <bits/stdc++.h>
using namespace std;

const int MAX_N = 50005;

struct Nut {
    int trai, phai, dem;
};

int n, m, q;
vector<int> ke[MAX_N], con[MAX_N];
int cha[MAX_N], thuTu[MAX_N], low_[MAX_N], conTro[MAX_N];
int vao[MAX_N], ra[MAX_N];

// Các con bị tách của w: danh sách theo thứ tự Euler, và đoạn Euler (tachTu, tachDen] mà chúng chiếm.
vector<int> conTach[MAX_N];
int tachTu[MAX_N], tachDen[MAX_N];

vector<Nut> cay(1, {0, 0, 0});
int goc[MAX_N];

int them(int cu, int l, int r, int x) {
    int moi = cay.size();
    cay.push_back(cay[cu]);
    cay[moi].dem++;

    if (l < r) {
        int giua = (l + r) / 2;

        if (x <= giua) {
            int t = them(cay[cu].trai, l, giua, x);
            cay[moi].trai = t;
        } else {
            int t = them(cay[cu].phai, giua + 1, r, x);
            cay[moi].phai = t;
        }
    }

    return moi;
}

// Lần DFS thứ nhất: tính thứ tự thăm, low và danh sách con (dùng ngăn xếp, không đệ quy).
void dfsTinhLow() {
    int dem = 0;
    vector<int> nganXep = {1};
    thuTu[1] = low_[1] = ++dem;

    while (!nganXep.empty()) {
        int u = nganXep.back();

        if (conTro[u] < (int)ke[u].size()) {
            int v = ke[u][conTro[u]++];

            if (!thuTu[v]) {
                cha[v] = u;
                con[u].push_back(v);
                thuTu[v] = low_[v] = ++dem;
                nganXep.push_back(v);
            } else if (v != cha[u]) {
                low_[u] = min(low_[u], thuTu[v]);
            }
        } else {
            nganXep.pop_back();
            if (cha[u]) low_[cha[u]] = min(low_[cha[u]], low_[u]);
        }
    }
}

// Lần DFS thứ hai: đánh số Euler sao cho các con bị tách của mỗi đỉnh đứng liền nhau.
void dfsDanhSo() {
    for (int w = 1; w <= n; w++) {
        auto biTach = [&](int c) { return low_[c] >= thuTu[w]; };

        stable_partition(con[w].begin(), con[w].end(), biTach);
        for (int c : con[w]) if (biTach(c)) conTach[w].push_back(c);
    }

    int dem = 0;
    fill(conTro, conTro + n + 1, 0);

    vector<int> nganXep = {1};
    vao[1] = ++dem;

    while (!nganXep.empty()) {
        int u = nganXep.back();

        if (conTro[u] < (int)con[u].size()) {
            int v = con[u][conTro[u]++];
            vao[v] = ++dem;
            nganXep.push_back(v);
        } else {
            ra[u] = dem;
            nganXep.pop_back();
        }
    }

    for (int w = 1; w <= n; w++) {
        tachTu[w] = vao[w];
        tachDen[w] = conTach[w].empty() ? vao[w] : ra[conTach[w].back()];
    }
}

// Con bị tách của w có cây con chứa u, hoặc 0 nếu u thuộc phần còn lại.
int thanhPhan(int u, int w) {
    if (vao[u] <= tachTu[w] || vao[u] > tachDen[w]) return 0;

    int thap = 0, cao = (int)conTach[w].size() - 1;
    while (thap < cao) {
        int giua = (thap + cao) / 2;

        if (vao[u] <= ra[conTach[w][giua]]) cao = giua;
        else thap = giua + 1;
    }

    return conTach[w][thap];
}

// Nhãn nhỏ thứ k trong thành phần c sau khi xóa w (c = 0 là phần còn lại).
int nhanThuK(int c, int w, int k) {
    int cong = c ? goc[ra[c]] : goc[n];
    int tru = c ? goc[vao[c] - 1] : goc[tachDen[w]];
    int bu = c ? 0 : goc[tachTu[w]];

    // Phần còn lại: mọi đỉnh - đoạn bị tách - w, trong đó đoạn bị tách = goc[tachDen] - goc[tachTu].
    auto soDinh = [&](int x, int y, int z, int l, int r) {
        int s = cay[x].dem - cay[y].dem + cay[z].dem;
        if (c == 0 && l <= w && w <= r) s--;
        return s;
    };

    if (soDinh(cong, tru, bu, 1, n) < k) return 0;

    int l = 1, r = n;
    while (l < r) {
        int giua = (l + r) / 2;
        int benTrai = soDinh(cay[cong].trai, cay[tru].trai, cay[bu].trai, l, giua);

        if (k <= benTrai) {
            cong = cay[cong].trai, tru = cay[tru].trai, bu = cay[bu].trai;
            r = giua;
        } else {
            k -= benTrai;
            cong = cay[cong].phai, tru = cay[tru].phai, bu = cay[bu].phai;
            l = giua + 1;
        }
    }

    return l;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m >> q;
    for (int i = 0; i < m; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    dfsTinhLow();
    dfsDanhSo();

    vector<int> dinhTaiViTri(n + 1);
    for (int u = 1; u <= n; u++) dinhTaiViTri[vao[u]] = u;
    for (int i = 1; i <= n; i++) goc[i] = them(goc[i - 1], 1, n, dinhTaiViTri[i]);

    while (q--) {
        int u, v, w, k;
        cin >> u >> v >> w >> k;

        int ketQua = 0;
        if (u != w && v != w) {
            int c = thanhPhan(u, w);

            if (c == thanhPhan(v, w)) ketQua = k == 0 ? 1 : nhanThuK(c, w, k);
        }

        cout << ketQua << '\n';
    }

    return 0;
}
