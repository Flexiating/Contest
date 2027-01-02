// SAI: chỉ nhớ dãy có ít nhất 4 đoạn, quên độ dài phải chẵn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    vector<long long> s(n + 1, 0);
    long long nho = LLONG_MAX, kq = LLONG_MIN;

    for (int i = 1; i <= n; i++) scanf("%lld", &s[i]), s[i] += s[i - 1];

    for (int r = 4; r <= n; r++) {
        nho = min(nho, s[r - 4]);
        kq = max(kq, s[r] - nho);
    }

    printf("%lld\n", kq);

    return 0;
}
