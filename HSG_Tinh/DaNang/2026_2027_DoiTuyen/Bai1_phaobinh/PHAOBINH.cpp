// Chọn cứ điểm - cây Fenwick, O(n log n)
//
// Cố định cứ điểm giữa y. Gọi trai là số cứ điểm bên trái thấp hơn y, phai là số cứ
// điểm bên phải thấp hơn y. Số bộ ba nhận y làm đỉnh là trai * phai.
//
// Nếu có tatCa cứ điểm thấp hơn y trong cả dãy thì phai = tatCa - trai.

#include <bits/stdc++.h>
using namespace std;

int n;
vector<int> cay;

void them(int viTri) {
    for (; viTri <= n; viTri += viTri & -viTri) cay[viTri]++;
}

int dem(int viTri) {
    int tong = 0;

    for (; viTri > 0; viTri -= viTri & -viTri) tong += cay[viTri];

    return tong;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;

    vector<long long> h(n);
    for (long long &x : h) cin >> x;

    vector<long long> daSap = h;
    sort(daSap.begin(), daSap.end());

    cay.assign(n + 1, 0);
    long long dapAn = 0;

    for (int y = 0; y < n; y++) {
        // tatCa cũng là số phần tử nhỏ hơn h[y], nên h[y] ứng với vị trí tatCa + 1.
        int tatCa = lower_bound(daSap.begin(), daSap.end(), h[y]) - daSap.begin();
        int trai = dem(tatCa);
        int phai = tatCa - trai;

        dapAn += 1LL * trai * phai;

        them(tatCa + 1);
    }

    cout << dapAn << endl;

    return 0;
}
