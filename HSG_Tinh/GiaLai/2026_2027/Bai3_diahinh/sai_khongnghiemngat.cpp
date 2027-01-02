// Sai: cho phép hai trạm liền nhau có độ cao bằng nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<int> a(n), w(n), t(n), g(n);
    for (int i = 0; i < n; i++) {
        scanf("%d", &a[i]);
        for (int x = a[i]; x; x /= 10) w[i] += x % 10;
    }
    auto b = a;
    sort(b.begin(), b.end());

    for (int luot = 0; luot < 2; luot++) {
        vector<int> c(n + 1);
        for (int j = 0; j < n; j++) {
            int i = luot ? n - 1 - j : j, h = upper_bound(b.begin(), b.end(), a[i]) - b.begin(), tot = 0;
            for (int p = h; p; p -= p & -p) tot = max(tot, c[p]);
            (luot ? g : t)[i] = tot += w[i];
            for (int p = h; p <= n; p += p & -p) c[p] = max(c[p], tot);
        }
    }

    int kq = 0;
    for (int i = 0; i < n; i++) kq = max(kq, t[i] + g[i] - w[i]);
    printf("%d\n", kq);
    return 0;
}
