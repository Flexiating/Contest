// Cặp số - sàng số nguyên tố, O(R log log R)
//
// b^2 - a^2 = (b - a)(b + a). Tích này chỉ là số nguyên tố khi b - a = 1,
// và khi đó nó bằng a + b = 2a + 1. Vậy chỉ cần đếm các a từ L tới R - 1
// mà 2a + 1 là số nguyên tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int L, R;
    cin >> L >> R;

    int lonNhat = 2 * R + 1;
    vector<bool> laHopSo(lonNhat + 1, false);

    for (int i = 2; (long long)i * i <= lonNhat; i++) {
        if (laHopSo[i]) continue;

        for (int j = i * i; j <= lonNhat; j += i) laHopSo[j] = true;
    }

    int dapAn = 0;

    for (int a = L; a < R; a++) {
        if (!laHopSo[2 * a + 1]) dapAn++;
    }

    cout << dapAn << endl;

    return 0;
}
