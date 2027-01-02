// Lời giải trâu: rút gọn bằng cách thử lần lượt mọi ước chung.

#include <bits/stdc++.h>
using namespace std;

void inPhanSo(long long tu, long long mau) {
    for (long long i = 2; i <= mau; i++) {
        while (tu % i == 0 && mau % i == 0) tu /= i, mau /= i;
    }

    cout << tu << ' ' << mau << '\n';
}

int main() {
    long long a, b, c, d;
    cin >> a >> b >> c >> d;

    inPhanSo(a * d + c * b, b * d);
    inPhanSo(max(a * d, c * b) - min(a * d, c * b), b * d);

    return 0;
}
