// Xếp thẻ - chỉ theo dõi thẻ m và các đoạn thẻ nhỏ hơn m, O((n + q) log n)
//
// Chỉ cần biết thẻ nào nhỏ hơn m ("nhỏ") và thẻ nào không nhỏ hơn m ("lớn", kể cả thẻ m).
//
// Sau một lượt trên [l, r] có s thẻ nhỏ và t thẻ lớn: các vị trí l, l + 2, l + 4, ... lần lượt nhận thẻ từ nhỏ nhất, các vị trí
// l + 1, l + 3, ... nhận thẻ từ lớn nhất. Vì vậy 2 * min(s, t) vị trí đầu xen kẽ nhỏ, lớn, các vị trí còn lại toàn một loại.
//
// Dãy được lưu thành các đoạn: toàn nhỏ, toàn lớn hoặc xen kẽ. Mỗi lượt xóa các đoạn nằm trong [l, r] rồi thêm nhiều nhất hai đoạn,
// nên tổng số đoạn phải xử lí là O(n + q).
//
// Thẻ m có đúng s thẻ nhỏ hơn nó trong [l, r] nên là thẻ nhỏ thứ s + 1, từ đó tính được vị trí mới của nó.

#include <bits/stdc++.h>
using namespace std;

enum Kieu { TOAN_LON, TOAN_NHO, XEN_KE };

struct Doan {
    Kieu kieu;
    int chanLe;   // với đoạn xen kẽ: thẻ nhỏ nằm ở các vị trí có tính chẵn lẻ này
};

map<int, Doan> doan;   // vị trí đầu của mỗi đoạn

// Tách để có một đoạn bắt đầu đúng ở vị trí i.
map<int, Doan>::iterator tach(int i) {
    auto it = doan.lower_bound(i);
    if (it != doan.end() && it->first == i) return it;
    --it;
    return doan.insert({i, it->second}).first;
}

int soTheNho(const Doan &d, int l, int r) {
    if (d.kieu == TOAN_LON) return 0;
    if (d.kieu == TOAN_NHO) return r - l + 1;

    int dau = l % 2 == d.chanLe ? l : l + 1;
    return dau > r ? 0 : (r - dau) / 2 + 1;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, m;
    cin >> n >> q >> m;

    int viTri = 0;
    for (int i = 1; i <= n; i++) {
        int p;
        cin >> p;
        if (p == m) viTri = i;
        doan[i] = {p < m ? TOAN_NHO : TOAN_LON, 0};
    }
    doan[n + 1] = {TOAN_LON, 0};

    while (q--) {
        int l, r;
        cin >> l >> r;

        auto cuoi = tach(r + 1);
        auto dau = tach(l);

        int s = 0;
        for (auto it = dau; it != cuoi; ++it) s += soTheNho(it->second, it->first, next(it)->first - 1);
        doan.erase(dau, cuoi);

        int t = r - l + 1 - s, xenKe = 2 * min(s, t);
        if (xenKe > 0) doan[l] = {XEN_KE, l % 2};
        if (xenKe < r - l + 1) doan[l + xenKe] = {s > t ? TOAN_NHO : TOAN_LON, 0};

        if (l <= viTri && viTri <= r) {
            int hang = s + 1, doDai = r - l + 1;

            if (hang <= (doDai + 1) / 2) viTri = l + 2 * (hang - 1);
            else viTri = l + 2 * (doDai - hang) + 1;
        }
    }

    cout << viTri << '\n';

    return 0;
}
