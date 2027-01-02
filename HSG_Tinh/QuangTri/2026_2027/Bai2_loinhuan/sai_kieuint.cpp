// Sai: dùng số nguyên 32 bit cho tổng.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    vector<unsigned> a(n);
    unsigned tong = 0;
    int ketQua = INT_MIN;

    for (int i = 0; i < n; i++) {
        int x;
        scanf("%d", &x);
        a[i] = x;
        tong += a[i];
        if (i >= m) tong -= a[i - m];
        if (i >= m - 1) ketQua = max(ketQua, (int)tong);
    }

    printf("%d\n", ketQua);
    return 0;
}
