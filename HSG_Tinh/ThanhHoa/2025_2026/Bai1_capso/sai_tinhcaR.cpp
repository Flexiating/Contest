// Sai: tính cả a = R, khi đó b = R + 1 đã vượt quá R.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int L, R;
    cin >> L >> R;

    int dapAn = 0;

    for (int a = L; a <= R; a++) {
        bool ok = true;

        for (int i = 2; i * i <= 2 * a + 1; i++) {
            if ((2 * a + 1) % i == 0) {
                ok = false;
                break;
            }
        }

        dapAn += ok;
    }

    cout << dapAn << endl;

    return 0;
}
