// SAI: quên điều kiện khoảng cách không quá M.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, k;
    scanf("%d %d %d", &n, &m, &k);

    vector<long long> f(k + 1, LLONG_MIN / 2);
    f[0] = 0;

    while (n--) {
        long long a;
        scanf("%lld", &a);
        for (int i = k; i >= 1; i--) f[i] = max(f[i], f[i - 1] + i * a);
    }

    printf("%lld\n", f[k]);

    return 0;
}
