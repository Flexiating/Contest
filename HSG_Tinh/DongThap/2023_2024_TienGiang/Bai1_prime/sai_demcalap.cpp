// SAI: đếm cả thừa số lặp lại, ví dụ 8 = 2 * 2 * 2 được tính là 3.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    int dapAn = 0, nhieuNhat = 0;

    while (n--) {
        int x;
        scanf("%d", &x);

        int y = x, dem = 0;
        for (int p = 2; p * p <= y; p++) {
            while (y % p == 0) y /= p, dem++;
        }
        if (y > 1) dem++;

        if (dem > nhieuNhat) nhieuNhat = dem, dapAn = x;
    }

    printf("%d\n", dapAn);

    return 0;
}
