// Lời giải trâu: xét mọi dãy có độ dài chẵn từ 4, O(N^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    vector<long long> a(n);
    for (long long &x : a) scanf("%lld", &x);

    long long totNhat = LLONG_MIN;

    for (int l = 0; l < n; l++) {
        long long tong = 0;

        for (int r = l; r < n; r++) {
            int doDai = r - l + 1;

            tong += a[r];
            if (doDai >= 4 && doDai % 2 == 0) totNhat = max(totNhat, tong);
        }
    }

    printf("%lld\n", totNhat);

    return 0;
}
