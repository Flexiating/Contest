// Đê chắn sóng - segment tree beats và cây Fenwick, O((n + Q) log^2 n)
//
// Thao tác "gán a_i = min(a_i, h)" trên đoạn: mỗi nút của cây phân đoạn lưu
//   - lon1: giá trị lớn nhất, dem1: số lần xuất hiện của nó;
//   - lon2: giá trị lớn thứ hai (khác lon1);
//   - tong: tổng của đoạn.
// Nếu h >= lon1 thì không có gì đổi. Nếu lon2 < h < lon1 thì chỉ các phần tử bằng lon1 đổi thành h,
// sửa được ngay tại nút. Ngược lại thì đi xuống hai con.
//
// Độ cao chỉ giảm, nên một đoạn đê đã mất an toàn thì không bao giờ an toàn lại. Khi có thao tác
// với h < C, mọi đoạn đê an toàn trong [l, r] trở thành không an toàn, mỗi đoạn chỉ đổi một lần.
//
// Cây Fenwick lưu các vị trí bắt đầu cụm: i an toàn còn i - 1 thì không. Số cụm trong [l, r] bằng
// số vị trí bắt đầu cụm trong [l + 1, r], cộng 1 nếu l an toàn.

#include <bits/stdc++.h>
using namespace std;

struct Nut {
    long long tong;
    int lon1, lon2, dem1;
};

int n, q, C;
vector<int> a;
vector<Nut> cay;

void gopNut(int v) {
    const Nut &x = cay[2 * v];
    const Nut &y = cay[2 * v + 1];
    Nut &z = cay[v];

    z.tong = x.tong + y.tong;

    if (x.lon1 == y.lon1) {
        z.lon1 = x.lon1;
        z.dem1 = x.dem1 + y.dem1;
        z.lon2 = max(x.lon2, y.lon2);
    } else if (x.lon1 > y.lon1) {
        z.lon1 = x.lon1;
        z.dem1 = x.dem1;
        z.lon2 = max(x.lon2, y.lon1);
    } else {
        z.lon1 = y.lon1;
        z.dem1 = y.dem1;
        z.lon2 = max(x.lon1, y.lon2);
    }
}

void haNut(int v, int h) {
    if (h >= cay[v].lon1) return;

    cay[v].tong -= (long long)(cay[v].lon1 - h) * cay[v].dem1;
    cay[v].lon1 = h;
}

void dayXuong(int v) {
    haNut(2 * v, cay[v].lon1);
    haNut(2 * v + 1, cay[v].lon1);
}

void dung(int v, int trai, int phai) {
    if (trai == phai) {
        cay[v] = {a[trai], a[trai], -1, 1};
        return;
    }

    int giua = (trai + phai) / 2;
    dung(2 * v, trai, giua);
    dung(2 * v + 1, giua + 1, phai);
    gopNut(v);
}

void capNhat(int v, int trai, int phai, int l, int r, int h) {
    if (r < trai || phai < l || cay[v].lon1 <= h) return;

    if (l <= trai && phai <= r && cay[v].lon2 < h) {
        haNut(v, h);
        return;
    }

    dayXuong(v);

    int giua = (trai + phai) / 2;
    capNhat(2 * v, trai, giua, l, r, h);
    capNhat(2 * v + 1, giua + 1, phai, l, r, h);
    gopNut(v);
}

pair<long long, int> hoi(int v, int trai, int phai, int l, int r) {
    if (r < trai || phai < l) return {0, 0};
    if (l <= trai && phai <= r) return {cay[v].tong, cay[v].lon1};

    dayXuong(v);

    int giua = (trai + phai) / 2;
    auto x = hoi(2 * v, trai, giua, l, r);
    auto y = hoi(2 * v + 1, giua + 1, phai, l, r);

    return {x.first + y.first, max(x.second, y.second)};
}

vector<int> fenwick;

void cong(int i, int x) {
    for (; i <= n; i += i & -i) fenwick[i] += x;
}

int tongDau(int i) {
    int s = 0;
    for (; i > 0; i -= i & -i) s += fenwick[i];
    return s;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q >> C;

    a.resize(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    cay.resize(4 * n + 4);
    dung(1, 1, n);

    vector<char> anToan(n + 2, 0);
    for (int i = 1; i <= n; i++) anToan[i] = a[i] >= C;

    fenwick.assign(n + 1, 0);
    set<int> viTriAnToan;

    for (int i = 1; i <= n; i++) {
        if (!anToan[i]) continue;

        viTriAnToan.insert(viTriAnToan.end(), i);
        if (!anToan[i - 1]) cong(i, 1);
    }

    while (q--) {
        int loai, l, r;
        cin >> loai >> l >> r;

        if (loai == 1) {
            int h;
            cin >> h;

            capNhat(1, 1, n, l, r, h);
            if (h >= C) continue;

            auto it = viTriAnToan.lower_bound(l);

            while (it != viTriAnToan.end() && *it <= r) {
                int i = *it;
                it = viTriAnToan.erase(it);
                anToan[i] = 0;

                if (!anToan[i - 1]) cong(i, -1);      // i không còn là đầu cụm
                if (anToan[i + 1]) cong(i + 1, 1);    // i + 1 trở thành đầu cụm
            }
        } else if (loai == 2) {
            cout << hoi(1, 1, n, l, r).first << '\n';
        } else if (loai == 3) {
            cout << hoi(1, 1, n, l, r).second << '\n';
        } else {
            cout << tongDau(r) - tongDau(l) + anToan[l] << '\n';
        }
    }

    return 0;
}
