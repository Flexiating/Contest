// Sai: khởi tạo kết quả bằng 0 nên sai khi mọi tổng đều âm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    scanf("%d %d", &n, &m);

    vector<long long> a(n);
    long long tong = 0, ketQua = 0;

    for (int i = 0; i < n; i++) {
        scanf("%lld", &a[i]);
        tong += a[i];
        if (i >= m) tong -= a[i - m];
        if (i >= m - 1) ketQua = max(ketQua, tong);
    }

    printf("%lld\n", ketQua);
    return 0;
}
