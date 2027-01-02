// Lời giải trâu: thử mọi ước của từng số.

#include <bits/stdc++.h>
using namespace std;

bool laNguyenTo(int x) {
    for (int i = 2; i < x; i++) {
        if (x % i == 0) return false;
    }

    return x >= 2;
}

int main() {
    int n;
    scanf("%d", &n);

    int dapAn = 0, nhieuNhat = 0;

    while (n--) {
        int x;
        scanf("%d", &x);

        int dem = 0;
        for (int p = 2; p <= x; p++) {
            if (x % p == 0 && laNguyenTo(p)) dem++;
        }

        if (dem > nhieuNhat) {
            nhieuNhat = dem;
            dapAn = x;
        }
    }

    printf("%d\n", dapAn);

    return 0;
}
