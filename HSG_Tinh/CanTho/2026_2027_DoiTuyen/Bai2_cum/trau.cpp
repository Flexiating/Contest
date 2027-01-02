// Chia cụm dự án - lời giải trâu O(2^N): thử mọi cách cắt.

#include <bits/stdc++.h>
using namespace std;

int n, k;
long long c, a[10005], kq = LLONG_MIN;

void thu(int i, long long loi) {
    if (i == n) {
        kq = max(kq, loi);
        return;
    }

    long long t = 0;

    for (int j = i; j < n && j - i < k; j++) {
        t += a[j];
        thu(j + 1, loi + t * t - c);
    }
}

int main() {
    cin >> n >> c >> k;
    for (int i = 0; i < n; i++) cin >> a[i];
    thu(0, 0);
    cout << kq << '\n';
}
