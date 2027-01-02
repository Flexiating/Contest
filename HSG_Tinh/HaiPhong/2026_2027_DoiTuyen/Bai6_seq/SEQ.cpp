// Dãy số - quét theo đầu phải và cây phân đoạn, O((n + q) log n)
//
// Cho đầu phải j chạy từ trái sang phải. Phần tử i < j ghép được với j khi
//   - i + x_i <= j <= i + y_i: i đang "bật". Bật i lúc j = i + x_i, tắt lúc j = i + y_i + 1;
//   - j - y_j <= i <= j - x_j: i nằm trong một đoạn liên tiếp.
//
// Gọi totNhat[i] là giá trị lớn nhất của a_j - a_i qua các j đã xét. Mỗi j cập nhật mọi i
// đang bật trong đoạn [j - y_j, j - x_j]. Truy vấn (l, r) được trả lời khi j = r: lấy giá trị
// lớn nhất của totNhat trên [l, r].
//
// Cây phân đoạn: mỗi nút giữ giá trị lớn nhất của -a_i với i đang bật, giá trị a_j lớn nhất
// chưa đẩy xuống, và giá trị totNhat lớn nhất. Làm hai lượt, lượt sau đổi dấu dãy a để có
// được a_i - a_j.

#include <bits/stdc++.h>
using namespace std;

const long long AM_VO_CUNG = -4e18 / 4;

int n, q;
vector<long long> a;
vector<int> x, y;

struct Nut {
    long long dangBat = AM_VO_CUNG;
    long long cho = AM_VO_CUNG;
    long long totNhat = AM_VO_CUNG;
};

vector<Nut> cay;

void apDung(int nut, long long giaTri) {
    cay[nut].cho = max(cay[nut].cho, giaTri);
    cay[nut].totNhat = max(cay[nut].totNhat, giaTri + cay[nut].dangBat);
}

void dayXuong(int nut) {
    if (cay[nut].cho == AM_VO_CUNG) return;

    apDung(2 * nut, cay[nut].cho);
    apDung(2 * nut + 1, cay[nut].cho);
    cay[nut].cho = AM_VO_CUNG;
}

void keoLen(int nut) {
    cay[nut].dangBat = max(cay[2 * nut].dangBat, cay[2 * nut + 1].dangBat);
    cay[nut].totNhat = max(cay[2 * nut].totNhat, cay[2 * nut + 1].totNhat);
}

void dat(int nut, int l, int r, int p, long long giaTri) {
    if (l == r) {
        cay[nut].dangBat = giaTri;
        cay[nut].cho = AM_VO_CUNG;
        return;
    }

    dayXuong(nut);
    int giua = (l + r) / 2;

    if (p <= giua)
        dat(2 * nut, l, giua, p, giaTri);
    else
        dat(2 * nut + 1, giua + 1, r, p, giaTri);

    keoLen(nut);
}

void capNhat(int nut, int l, int r, int u, int v, long long giaTri) {
    if (v < l || r < u) return;

    if (u <= l && r <= v) {
        apDung(nut, giaTri);
        return;
    }

    dayXuong(nut);
    int giua = (l + r) / 2;

    capNhat(2 * nut, l, giua, u, v, giaTri);
    capNhat(2 * nut + 1, giua + 1, r, u, v, giaTri);

    keoLen(nut);
}

long long hoiMax(int nut, int l, int r, int u, int v) {
    if (v < l || r < u) return AM_VO_CUNG;
    if (u <= l && r <= v) return cay[nut].totNhat;

    dayXuong(nut);
    int giua = (l + r) / 2;

    return max(hoiMax(2 * nut, l, giua, u, v), hoiMax(2 * nut + 1, giua + 1, r, u, v));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    a.resize(n + 1);
    x.resize(n + 1);
    y.resize(n + 1);

    vector<vector<int>> bat(n + 2), tat(n + 2);

    for (int i = 1; i <= n; i++) {
        cin >> a[i] >> x[i] >> y[i];
        if (i + x[i] <= n) bat[i + x[i]].push_back(i);
        if (i + y[i] + 1 <= n) tat[i + y[i] + 1].push_back(i);
    }

    cin >> q;

    vector<vector<pair<int, int>>> theoR(n + 1);

    for (int id = 0; id < q; id++) {
        int l, r;
        cin >> l >> r;
        theoR[r].push_back({l, id});
    }

    vector<long long> dapAn(q, -1);

    for (int luot = 0; luot < 2; luot++) {
        cay.assign(4 * n + 4, Nut());

        for (int j = 1; j <= n; j++) {
            for (int i : bat[j]) dat(1, 1, n, i, -a[i]);
            for (int i : tat[j]) dat(1, 1, n, i, AM_VO_CUNG);

            int u = max(1, j - y[j]), v = j - x[j];
            if (u <= v) capNhat(1, 1, n, u, v, a[j]);

            for (auto [l, id] : theoR[j]) dapAn[id] = max(dapAn[id], hoiMax(1, 1, n, l, j));
        }

        for (long long &giaTri : a) giaTri = -giaTri;
    }

    for (long long kq : dapAn) cout << kq << '\n';

    return 0;
}
