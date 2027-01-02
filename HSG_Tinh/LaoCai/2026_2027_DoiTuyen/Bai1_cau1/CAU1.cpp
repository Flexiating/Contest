// Đếm số phần tử - xử lí ngoại tuyến với cây Fenwick, O((n + Q) log n)
//
// Sắp xếp các phần tử và các câu hỏi theo giá trị. Khi xử lí câu hỏi có ngưỡng K, mọi phần tử không quá K đã được đánh dấu vào
// cây Fenwick theo vị trí, nên kết quả là số vị trí được đánh dấu trong đoạn [L, R].

#include <bits/stdc++.h>
using namespace std;

struct CauHoi {
    int k, l, r, soThuTu;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<pair<int, int>> a(n);   // (giá trị, vị trí)
    for (int i = 0; i < n; i++) {
        cin >> a[i].first;
        a[i].second = i + 1;
    }
    sort(a.begin(), a.end());

    vector<CauHoi> hoi(q);
    for (int i = 0; i < q; i++) {
        cin >> hoi[i].l >> hoi[i].r >> hoi[i].k;
        hoi[i].soThuTu = i;
    }
    sort(hoi.begin(), hoi.end(), [](const CauHoi &x, const CauHoi &y) { return x.k < y.k; });

    vector<int> cay(n + 1, 0), ketQua(q);
    auto dem = [&](int i) {
        int t = 0;
        for (; i > 0; i -= i & -i) t += cay[i];
        return t;
    };

    int daThem = 0;
    for (const CauHoi &h : hoi) {
        while (daThem < n && a[daThem].first <= h.k) {
            for (int i = a[daThem].second; i <= n; i += i & -i) cay[i]++;
            daThem++;
        }

        ketQua[h.soThuTu] = dem(h.r) - dem(h.l - 1);
    }

    for (int x : ketQua) cout << x << '\n';

    return 0;
}
