// Tổng ước - đếm số chính phương, O(Q)
//
// Tổng các ước của n là số lẻ khi và chỉ khi n là số chính phương hoặc gấp đôi một số chính
// phương. Thật vậy, các thừa số nguyên tố lẻ của n phải có số mũ chẵn, còn số mũ của 2 tuỳ ý.
//
// Hai loại này không trùng nhau, nên số các số như vậy từ 1 tới x là
//     phần nguyên của căn(x) + phần nguyên của căn(x / 2).

#include <bits/stdc++.h>
using namespace std;

long long can(long long x) {
    long long r = sqrtl((long double)x);

    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;

    return r;
}

long long dem(long long x) {
    return can(x) + can(x / 2);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int q;
    cin >> q;

    while (q--) {
        long long l, r;
        cin >> l >> r;
        cout << dem(r) - dem(l - 1) << '\n';
    }

    return 0;
}
