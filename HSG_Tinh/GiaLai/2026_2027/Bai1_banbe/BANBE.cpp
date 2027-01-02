// Cặp số bạn bè - bù trừ với cây Fenwick, O(n log n)
//
// Số cặp thỏa ít nhất một điều kiện = (số cặp có |i - j| <= k) + (số cặp có |a_i - a_j| <= s) - (số cặp thỏa cả hai).
//   - Số thứ nhất: với mỗi j có min(k, j - 1) chỉ số i đứng trước.
//   - Số thứ hai: sắp xếp dãy rồi dùng hai con trỏ.
//   - Số thứ ba: trượt cửa sổ k phần tử đứng trước j, dùng cây Fenwick đếm số giá trị trong [a_j - s, a_j + s].

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n, k, s;
    cin >> n >> k >> s;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    vector<long long> b = a;
    sort(b.begin(), b.end());

    long long ketQua = 0;

    for (int j = 0; j < n; j++) ketQua += min<long long>(k, j);

    if (s >= 0) {
        for (int i = 0, j = 0; j < n; j++) {
            while (b[j] - b[i] > s) i++;
            ketQua += j - i;
        }

        vector<int> cay(n + 1, 0);

        auto them = [&](int viTri, int giaTri) {
            for (viTri++; viTri <= n; viTri += viTri & -viTri) cay[viTri] += giaTri;
        };
        auto demTruoc = [&](int viTri) {
            int tong = 0;
            for (; viTri > 0; viTri -= viTri & -viTri) tong += cay[viTri];
            return tong;
        };
        auto viTriCua = [&](long long x) { return int(lower_bound(b.begin(), b.end(), x) - b.begin()); };

        for (int j = 0; j < n; j++) {
            if (j > k) them(viTriCua(a[j - k - 1]), -1);

            ketQua -= demTruoc(viTriCua(a[j] + s + 1)) - demTruoc(viTriCua(a[j] - s));

            them(viTriCua(a[j]), 1);
        }
    }

    cout << ketQua << '\n';

    return 0;
}
