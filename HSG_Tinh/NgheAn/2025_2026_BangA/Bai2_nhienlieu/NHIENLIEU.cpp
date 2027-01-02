// Nhiên liệu - giá nhỏ nhất tính từ đầu, tìm kiếm nhị phân, O((N + q) log N)
//
// Giá phải trả ở ngày i là giá nhỏ nhất trong các ngày 1 .. i. Dãy này không tăng, nên các
// ngày trả đúng giá x nằm liền nhau. Tìm hai đầu của đoạn đó bằng tìm kiếm nhị phân rồi lấy
// phần chung với [L, R].

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<int> gia(n);

    for (int i = 0; i < n; i++) {
        cin >> gia[i];
        if (i > 0) gia[i] = min(gia[i], gia[i - 1]);
    }

    int q;
    cin >> q;

    while (q--) {
        int l, r, x;
        cin >> l >> r >> x;

        // Các ngày có giá đúng bằng x (tính từ 0) là [dau, cuoi).
        int dau = lower_bound(gia.begin(), gia.end(), x, greater<int>()) - gia.begin();
        int cuoi = upper_bound(gia.begin(), gia.end(), x, greater<int>()) - gia.begin();

        cout << max(0, min(r, cuoi) - max(l - 1, dau)) << '\n';
    }

    return 0;
}
