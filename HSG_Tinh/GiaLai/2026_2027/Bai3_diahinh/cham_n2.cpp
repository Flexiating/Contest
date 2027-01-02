// Chậm: quy hoạch động thử mọi cặp trạm, O(n^2).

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

    int kq = 0;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < i; j++) if (a[j] < a[i]) t[i] = max(t[i], t[j]);
        t[i] += w[i];
    }
    for (int i = n - 1; i >= 0; i--) {
        for (int j = i + 1; j < n; j++) if (a[j] < a[i]) g[i] = max(g[i], g[j]);
        g[i] += w[i];
        kq = max(kq, t[i] + g[i] - w[i]);
    }
    printf("%d\n", kq);
    return 0;
}
