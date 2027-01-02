// Giá thuê phòng - O((N + Q) log N)
//
// Giá nào cũng tăng theo ngày, nên giá rẻ nhất của mỗi ngày cũng tăng dần. Vậy
// số tiền lớn nhất là giá rẻ nhất của ngày cuối: min(a_i + d_i * x), x = k - 1.
//
// Cây phân đoạn theo số sao, mỗi nút giữ bao lồi dưới của các đường thẳng
// a_i + d_i * x trong nút. Xử lí các khách theo x tăng dần thì con trỏ trên mỗi
// bao lồi chỉ tiến về phía đường có d nhỏ hơn.

#include <bits/stdc++.h>
using namespace std;

struct Duong {
    long long d, a;

    long long tai(long long x) const { return a + d * x; }
};

int n;
vector<Duong> khachSan;
vector<vector<Duong>> nut;     // trong lúc dựng: mọi đường của nút, d giảm dần
vector<size_t> conTro;

// Giữ lại các đường nằm trên bao lồi dưới.
vector<Duong> baoLoi(const vector<Duong> &v) {
    vector<Duong> bao;

    for (const Duong &moi : v) {
        if (!bao.empty() && bao.back().d == moi.d) {
            if (bao.back().a <= moi.a) continue;
            bao.pop_back();
        }

        while (bao.size() >= 2) {
            const Duong &p = bao[bao.size() - 2], &q = bao.back();

            // q thừa nếu moi cắt p không muộn hơn lúc q cắt p.
            __int128 trai = (__int128) (moi.a - p.a) * (p.d - q.d);
            __int128 phai = (__int128) (q.a - p.a) * (p.d - moi.d);

            if (trai > phai) break;
            bao.pop_back();
        }

        bao.push_back(moi);
    }

    return bao;
}

void dung(int x, int l, int r) {
    if (l == r) {
        nut[x] = {khachSan[l]};
        return;
    }

    int giua = (l + r) / 2;
    dung(2 * x, l, giua);
    dung(2 * x + 1, giua + 1, r);

    auto truoc = [](const Duong &p, const Duong &q) { return p.d > q.d; };

    nut[x].resize(nut[2 * x].size() + nut[2 * x + 1].size());
    merge(nut[2 * x].begin(), nut[2 * x].end(), nut[2 * x + 1].begin(), nut[2 * x + 1].end(), nut[x].begin(), truoc);

    // Đường bị loại ở nút con cũng không có ích ở nút cha, nên rút gọn ngay.
    nut[x] = baoLoi(nut[x]);
}

long long hoi(int x, int l, int r, int tu, int den, long long ngay) {
    if (den < l || r < tu) return LLONG_MAX;

    if (tu <= l && r <= den) {
        size_t &p = conTro[x];

        while (p + 1 < nut[x].size() && nut[x][p + 1].tai(ngay) <= nut[x][p].tai(ngay)) p++;

        return nut[x][p].tai(ngay);
    }

    int giua = (l + r) / 2;

    return min(hoi(2 * x, l, giua, tu, den, ngay), hoi(2 * x + 1, giua + 1, r, tu, den, ngay));
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    khachSan.resize(n + 1);
    for (int i = 1; i <= n; i++) cin >> khachSan[i].a >> khachSan[i].d;

    nut.resize(4 * n + 4);
    conTro.assign(4 * n + 4, 0);
    dung(1, 1, n);

    int q;
    cin >> q;

    vector<array<long long, 4>> khach(q);   // (ngày cuối, l, r, số thứ tự)

    for (int i = 0; i < q; i++) {
        long long l, r, k;
        cin >> l >> r >> k;
        khach[i] = {k - 1, l, r, i};
    }

    sort(khach.begin(), khach.end());

    vector<long long> dapAn(q);

    for (auto [ngay, l, r, i] : khach) dapAn[i] = hoi(1, 1, n, l, r, ngay);

    for (long long x : dapAn) cout << x << '\n';

    return 0;
}
