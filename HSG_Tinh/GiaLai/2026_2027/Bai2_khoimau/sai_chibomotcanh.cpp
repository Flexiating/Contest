// Sai: lấy cả thành phần liên thông, khi có 4 đỉnh bậc lẻ chỉ bỏ một khối rẻ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int t;
    scanf("%d", &t);

    while (t--) {
        int n;
        scanf("%d", &n);
        int g[5] = {0, 1, 2, 3, 4}, bac[5] = {};
        long long tong[5] = {};
        int re[5];
        fill(re, re + 5, INT_MAX);
        vector<array<int, 3>> b(n);

        for (auto &[x, v, y] : b) {
            scanf("%d %d %d", &x, &v, &y);
            bac[x]++, bac[y]++;
            int cu = g[y];
            for (int &k : g) if (k == cu) k = g[x];
        }
        for (auto [x, v, y] : b) {
            tong[g[x]] += v;
            if (x != y) re[g[x]] = min(re[g[x]], v);
        }

        long long kq = 0;
        for (int i = 1; i <= 4; i++) {
            int le = 0;
            for (int j = 1; j <= 4; j++) le += g[j] == i && bac[j] % 2;
            kq = max(kq, tong[i] - (le > 2 ? re[i] : 0));
        }
        printf("%lld\n", kq);
    }
    return 0;
}
