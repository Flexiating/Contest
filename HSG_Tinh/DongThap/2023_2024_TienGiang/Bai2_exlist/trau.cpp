// Lời giải trâu: xét mọi đoạn, O(n^2).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    vector<int> a(n);
    for (int &x : a) scanf("%d", &x);

    pair<long long, long long> totNhat = {0, 0};

    for (int l = 0; l < n; l++) {
        long long tong = 0;

        for (int r = l; r < n; r++) {
            tong += a[r];
            if (a[l] == a[r]) totNhat = max(totNhat, {r - l + 1LL, tong});
        }
    }

    printf("%lld %lld\n", totNhat.first, totNhat.second);

    return 0;
}
