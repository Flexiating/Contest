// SAI: chỉ tính số nguyên tố và bình phương của số nguyên tố.

#include <bits/stdc++.h>
using namespace std;

int main() {
    const int M = 1000000;
    vector<int> h(M + 1), c(M + 1);
    vector<long long> s;
    for (long long p = 2; p <= M; p++) { c[p] = c[p - 1]; if (h[p]) continue; c[p]++; s.push_back(p * p); for (long long j = p * p; j <= M; j += p) h[j] = 1; }
    int t;
    scanf("%d", &t);
    while (t--) {
        long long a, b;
        scanf("%lld %lld", &a, &b);
        printf("%lld\n", (long long) (upper_bound(s.begin(), s.end(), b) - lower_bound(s.begin(), s.end(), a)) + (b <= M ? c[b] - c[a - 1] : 0));
    }
}
