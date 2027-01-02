// Lời giải trâu: đếm ước của từng số trong từng truy vấn.

#include <bits/stdc++.h>
using namespace std;

int demUoc(int x) {
    int dem = 0;

    for (int i = 1; i * i <= x; i++) {
        if (x % i == 0) dem += (i * i == x ? 1 : 2);
    }

    return dem;
}

int main() {
    int t;
    scanf("%d", &t);

    while (t--) {
        int x, y, ketQua = 0;
        scanf("%d %d", &x, &y);

        for (int i = x; i <= y; i++) ketQua += demUoc(demUoc(i)) == 2;

        printf("%d\n", ketQua);
    }

    return 0;
}
