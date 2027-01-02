// Lời giải trâu: kiểm tra số nguyên tố bằng cách thử mọi ước nhỏ hơn nó.

#include <bits/stdc++.h>
using namespace std;

bool laNguyenTo(int x) {
    if (x < 2) return false;

    for (int d = 2; d < x; d++)
        if (x % d == 0) return false;

    return true;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, dapAn = 0;
    cin >> n;

    while (n--) {
        int x;
        cin >> x;

        int tong = 0;
        for (int y = x; y > 0; y /= 10) tong += y % 10;

        if (laNguyenTo(x) && laNguyenTo(tong)) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
