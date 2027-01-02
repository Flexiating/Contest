// Chia việc - cộng, trừ hai phân số rồi rút gọn
//
// a/b + c/d = (a*d + c*b) / (b*d). Các số không quá 10^9 nên tử không quá 2 * 10^18,
// vẫn vừa kiểu long long.

#include <bits/stdc++.h>
using namespace std;

void inPhanSo(long long tu, long long mau) {
    long long uoc = __gcd(tu, mau);    // tu = 0 thì uoc = mau, phân số thành 0/1

    cout << tu / uoc << ' ' << mau / uoc << '\n';
}

int main() {
    long long a, b, c, d;
    cin >> a >> b >> c >> d;

    inPhanSo(a * d + c * b, b * d);
    inPhanSo(llabs(a * d - c * b), b * d);

    return 0;
}
