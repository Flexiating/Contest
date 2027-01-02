// Sai: coi 1 là số nguyên tố.

#include <bits/stdc++.h>
using namespace std;

const int MAX = 1000000;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    vector<bool> nguyenTo(MAX + 1, true);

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
