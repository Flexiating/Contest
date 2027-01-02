// Sai: kiểm tra số lượng ước thay vì tổng các ước.

#include <bits/stdc++.h>
using namespace std;

int main() {
    vector<long long> s(1001), d(1001);
    for (int c = 1; c <= 1000; c++) {
        int u = 0;
        for (int i = 1; i <= c; i++) if (c * c % i == 0) u += 1 + (i != c);
        bool nt = u > 1;
        for (int i = 2; i < u; i++) nt &= u % i != 0;
        s[c] = s[c - 1] + c * c, d[c] = d[c - 1] + nt;
    }
    int t;
    scanf("%d", &t);
    while (t--) {
        int a, b;
        scanf("%d %d", &a, &b);
        int x = sqrt(a - 1), y = sqrt(b);
        printf("%lld %lld\n", s[y] - s[x], d[y] - d[x]);
    }
    return 0;
}
