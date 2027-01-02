// Cặp ghép trên cây - O(N log N + Q log^2 N)
//
// Cặp ghép lớn nhất trên cây: xét từ lá lên, đỉnh nào có một con còn trống thì ghép
// ngay với con đó. Một đỉnh còn trống khi mọi con của nó đều đã được ghép.
//
// Chia cây thành các đường nặng. Với mỗi đỉnh u giữ phần từ các con nhẹ (chỉ tính
// cạnh đang còn): số con còn trống và số cặp trong các cây con đó. Trên một đường
// nặng, mỗi đỉnh là một hàm nhận "con nặng có còn trống không" và trả về "u có còn
// trống không" cùng số cặp thêm vào. Cạnh nặng bị cắt thì hàm bỏ qua đầu vào. Các
// hàm ghép với nhau được, nên dùng cây phân đoạn trên mỗi đường nặng.
//
// Truy vấn x: tìm đỉnh cao nhất còn nối với x, rồi lấy kết quả từ đỉnh đó tới cuối
// đường nặng của nó.

#include <bits/stdc++.h>
using namespace std;

// Với đầu vào b (0 hoặc 1): con trống ra là ra[b], số cặp thêm vào là them[b].
// Nếu cat = true thì số cặp ở phía dưới không được tính.
struct Ham {
    int ra[2], them[2];
    bool cat;
};

// Hàm của đoạn phía dưới chạy trước, rồi tới đoạn phía trên.
Ham ghep(const Ham &tren, const Ham &duoi) {
    Ham kq;

    for (int b = 0; b < 2; b++) {
        int giua = duoi.ra[b];

        kq.ra[b] = tren.ra[giua];
        kq.them[b] = tren.them[giua] + (tren.cat ? 0 : duoi.them[b]);
    }

    kq.cat = tren.cat || duoi.cat;

    return kq;
}

int n;
vector<vector<int>> ke;
vector<int> cha, conNang, dinhDau, viTri, cuoiDuong;
vector<int> soTrong, soCapNhe;     // phần từ các con nhẹ
vector<bool> conCanh;              // cạnh từ v lên cha còn hay không
vector<Ham> cay;

Ham hamCua(int u) {
    Ham h;
    bool nang = (conNang[u] != 0 && conCanh[conNang[u]]);

    for (int b = 0; b < 2; b++) {
        bool ghepDuoc = soTrong[u] > 0 || (nang && b == 1);

        h.ra[b] = ghepDuoc ? 0 : 1;
        h.them[b] = soCapNhe[u] + (ghepDuoc ? 1 : 0);
    }

    h.cat = !nang;

    return h;
}

void dung(int nut, int l, int r, const vector<int> &dinh) {
    if (l == r) {
        cay[nut] = hamCua(dinh[l]);
        return;
    }

    int giua = (l + r) / 2;
    dung(2 * nut, l, giua, dinh);
    dung(2 * nut + 1, giua + 1, r, dinh);
    cay[nut] = ghep(cay[2 * nut], cay[2 * nut + 1]);
}

void sua(int nut, int l, int r, int p, const Ham &h) {
    if (l == r) {
        cay[nut] = h;
        return;
    }

    int giua = (l + r) / 2;

    if (p <= giua) sua(2 * nut, l, giua, p, h);
    else           sua(2 * nut + 1, giua + 1, r, p, h);

    cay[nut] = ghep(cay[2 * nut], cay[2 * nut + 1]);
}

Ham lay(int nut, int l, int r, int a, int b) {
    if (a <= l && r <= b) return cay[nut];

    int giua = (l + r) / 2;

    if (b <= giua) return lay(2 * nut, l, giua, a, b);
    if (a > giua)  return lay(2 * nut + 1, giua + 1, r, a, b);

    return ghep(lay(2 * nut, l, giua, a, b), lay(2 * nut + 1, giua + 1, r, a, b));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    ke.resize(n + 1);

    for (int u = 1; u <= n; u++) {
        int bac;
        cin >> bac;

        ke[u].resize(bac);
        for (int &v : ke[u]) cin >> v;
    }

    cha.assign(n + 1, 0);
    conNang.assign(n + 1, 0);
    dinhDau.assign(n + 1, 0);
    viTri.assign(n + 1, 0);
    cuoiDuong.assign(n + 1, 0);
    soTrong.assign(n + 1, 0);
    soCapNhe.assign(n + 1, 0);
    conCanh.assign(n + 1, true);
    conCanh[1] = false;

    vector<int> thuTu = {1}, co(n + 1, 1);

    for (int i = 0; i < (int) thuTu.size(); i++) {
        int u = thuTu[i];

        for (int v : ke[u]) {
            if (v == cha[u]) continue;
            cha[v] = u;
            thuTu.push_back(v);
        }
    }

    for (int i = n - 1; i > 0; i--) {
        int v = thuTu[i], u = cha[v];

        co[u] += co[v];
        if (conNang[u] == 0 || co[v] > co[conNang[u]]) conNang[u] = v;
    }

    // Đánh số để mỗi đường nặng chiếm một đoạn liên tiếp.
    vector<int> dinh(n);
    int dem = 0;

    for (int u : thuTu) {
        if (u != 1 && conNang[cha[u]] == u) continue;

        for (int v = u; v != 0; v = conNang[v]) {
            dinhDau[v] = u;
            viTri[v] = dem;
            dinh[dem++] = v;
        }

        cuoiDuong[u] = dem - 1;
    }

    // Lúc đầu mọi cạnh đều còn: tính trực tiếp từ lá lên.
    vector<int> trong(n + 1), soCap(n + 1);

    for (int i = n - 1; i >= 0; i--) {
        int u = thuTu[i], c = conNang[u];
        bool ghepDuoc = soTrong[u] > 0 || (c != 0 && trong[c]);

        trong[u] = !ghepDuoc;
        soCap[u] = soCapNhe[u] + ghepDuoc + (c != 0 ? soCap[c] : 0);

        if (dinhDau[u] == u && u != 1) {
            soTrong[cha[u]] += trong[u];
            soCapNhe[cha[u]] += soCap[u];
        }
    }

    cay.resize(4 * n);
    dung(1, 0, n - 1, dinh);

    set<int> dauManh = {0};   // vị trí các đỉnh không còn cạnh lên cha
    for (int u = 2; u <= n; u++) {
        if (dinhDau[u] == u) dauManh.insert(viTri[u]);
    }

    auto ketQua = [&](int u) {   // xét từ u tới cuối đường nặng, phía dưới không có gì
        return lay(1, 0, n - 1, viTri[u], cuoiDuong[dinhDau[u]]);
    };

    auto capNhat = [&](int u) { sua(1, 0, n - 1, viTri[u], hamCua(u)); };

    int q;
    cin >> q;

    while (q--) {
        int loai;
        cin >> loai;

        if (loai == 2) {
            int x;
            cin >> x;

            while (true) {
                int v = dinh[*prev(dauManh.upper_bound(viTri[x]))];   // đỉnh cao nhất trong đường này

                if (!conCanh[v]) {
                    x = v;
                    break;
                }

                x = cha[v];
            }

            cout << ketQua(x).them[0] << '\n';
            continue;
        }

        int u, v;
        cin >> u >> v;
        if (cha[u] == v) swap(u, v);   // v là con của u

        bool nhe = (dinhDau[v] == v);

        // Gỡ phần đóng góp cũ của các đầu đường nặng trên đường lên gốc, sửa, rồi cộng lại.
        vector<int> dauDuong;
        if (nhe) dauDuong.push_back(v);
        for (int x = dinhDau[u]; x != 1; x = dinhDau[cha[x]]) dauDuong.push_back(x);

        vector<Ham> cu;
        for (int x : dauDuong) cu.push_back(ketQua(x));

        size_t batDau = 0;

        if (nhe) {
            int dau = conCanh[v] ? -1 : 1;
            soTrong[u] += dau * cu[0].ra[0];
            soCapNhe[u] += dau * cu[0].them[0];
            batDau = 1;
        } else if (conCanh[v]) {
            dauManh.insert(viTri[v]);
        } else {
            dauManh.erase(viTri[v]);
        }

        conCanh[v] = !conCanh[v];
        capNhat(u);

        for (size_t i = batDau; i < dauDuong.size(); i++) {
            int x = dauDuong[i];
            if (!conCanh[x]) break;   // phía trên không thấy thay đổi

            Ham moi = ketQua(x);

            soTrong[cha[x]] += moi.ra[0] - cu[i].ra[0];
            soCapNhe[cha[x]] += moi.them[0] - cu[i].them[0];
            capNhat(cha[x]);
        }
    }

    return 0;
}
