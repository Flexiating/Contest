// SAI: khởi tạo kết quả bằng 0, hỏng khi mọi tổng đều âm.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    vector<long long> s(n + 1, 0);
    long long nho[2] = {LLONG_MAX, LLONG_MAX}, kq = 0;

    for (int i = 1; i <= n; i++) scanf("%lld", &s[i]), s[i] += s[i - 1];

    for (int r = 4; r <= n; r++) {
        nho[r % 2] = min(nho[r % 2], s[r - 4]);
        kq = max(kq, s[r] - nho[r % 2]);
    }

    printf("%lld\n", kq);

    return 0;
}
