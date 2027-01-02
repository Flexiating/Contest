// Đèn trang trí - số chính phương, O(q)
//
// Đèn số x bị đảo đúng bằng số ước của x lần. Số ước là số lẻ khi và chỉ khi x là số chính
// phương, nên các đèn đang bật là 1, 4, 9, 16, ...
//
// Trong đoạn [L, R]: số đèn bật là can(R) - can(L - 1), đèn lớn nhất là can(R) bình phương.

#include <bits/stdc++.h>
using namespace std;

long long can(long long x) {
    long long r = sqrtl((long double)x);

    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;

    return r;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long n;
    int q;
    cin >> n >> q;

    while (q--) {
        long long l, r;
        cin >> l >> r;

        long long lon = can(r), dem = lon - can(l - 1);

        if (dem == 0)
            cout << "0 0\n";
        else
            cout << dem << ' ' << lon * lon << '\n';
    }

    return 0;
}
