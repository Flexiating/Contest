// Đa dạng hàng hoá - cây Fenwick, xử lí truy vấn theo đầu phải, O((N + Q) log N)
//
// Duyệt R tăng dần. Với mỗi mã hàng, chỉ đánh dấu lần xuất hiện cuối cùng tính tới R. Khi đó
// số mã khác nhau trong đoạn [L, R] bằng số dấu nằm từ L tới R.

#include <bits/stdc++.h>
using namespace std;

int n, q;
vector<int> cay;

void cong(int viTri, int giaTri) {
    for (; viTri <= n; viTri += viTri & -viTri) cay[viTri] += giaTri;
}

int tong(int viTri) {
    int kq = 0;
    for (; viTri > 0; viTri -= viTri & -viTri) kq += cay[viTri];

    return kq;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> q;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    vector<vector<pair<int, int>>> theoR(n + 1);

    for (int id = 0; id < q; id++) {
        int l, r;
        cin >> l >> r;
        theoR[r].push_back({l, id});
    }

    cay.assign(n + 1, 0);
    map<int, int> lanCuoi;
    vector<int> dapAn(q);

    for (int r = 1; r <= n; r++) {
        int &cuoi = lanCuoi[a[r]];
        if (cuoi > 0) cong(cuoi, -1);

        cuoi = r;
        cong(r, 1);

        for (auto [l, id] : theoR[r]) dapAn[id] = tong(r) - tong(l - 1);
    }

    for (int x : dapAn) cout << x << '\n';

    return 0;
}
