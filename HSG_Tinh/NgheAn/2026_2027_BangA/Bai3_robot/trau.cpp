// Lời giải trâu: thử mọi cách chia nhóm.

#include <bits/stdc++.h>
using namespace std;

int n;
long long x, w[200005];

long long thu(int i) {
    if (i == n) return 0;

    long long totNhat = LLONG_MAX, tong = 0;

    for (int j = i; j < n; j++) {
        tong += w[j];
        totNhat = min(totNhat, tong * tong + x + thu(j + 1));
    }

    return totNhat;
}

int main() {
    cin >> n >> x;
    for (int i = 0; i < n; i++) cin >> w[i];

    cout << thu(0) << endl;

    return 0;
}
