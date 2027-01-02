// Nguyên tố đặc biệt - sàng số nguyên tố
//
// Sàng mọi số nguyên tố tới 10^6. Một số là đặc biệt khi nó và tổng các chữ số của nó đều
// là số nguyên tố.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1000000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<bool> nguyenTo(MAX + 1, true);
    nguyenTo[0] = nguyenTo[1] = false;

    for (int p = 2; p * p <= MAX; p++)
        if (nguyenTo[p])
            for (int x = p * p; x <= MAX; x += p) nguyenTo[x] = false;

    int n, dapAn = 0;
    cin >> n;

    while (n--) {
        int x;
        cin >> x;

        int tong = 0;
        for (int y = x; y > 0; y /= 10) tong += y % 10;

        if (nguyenTo[x] && nguyenTo[tong]) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
