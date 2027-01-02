// CHẬM: quy hoạch động tìm số lớn nhất bằng cách duyệt, O(N * M * K).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);

    vector<long long> a(n);
    for (long long &x : a) scanf("%lld", &x);

    vector<long long> f = a;

    for (int i = 2; i <= k; i++) {
        vector<long long> g(n, LLONG_MIN / 2);

        for (int p = 0; p < n; p++) {
            for (int t = max(0, p - m); t < p; t++) g[p] = max(g[p], f[t]);
            if (g[p] > 0) g[p] += i * a[p];
        }

        f = g;
    }

    printf("%lld\n", *max_element(f.begin(), f.end()));

    return 0;
}
