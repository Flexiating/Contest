// Lời giải trâu: xét mọi cặp, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    long long k;
    scanf("%d %lld", &n, &k);

    vector<long long> a(n);
    for (long long &x : a) scanf("%lld", &x);

    long long ketQua = 0;

    for (int i = 0; i < n; i++) {
        long long nhoNhat = a[i];

        for (int j = i; j < n; j++) {
            nhoNhat = min(nhoNhat, a[j]);
            if (a[i] + nhoNhat - a[j] <= k) ketQua++;
        }
    }

    printf("%lld\n", ketQua);

    return 0;
}
