// Lời giải trâu: thử mọi tập con, với mỗi tổng thử mọi dãy số liên tiếp.

#include <bits/stdc++.h>
using namespace std;

int n, k;
long long a[45], dapAn = 0;

bool laKChinhPhuong(long long s) {
    for (long long x = 1; x * x <= s; x++) {
        long long t = 0;

        for (long long y = x; y < x + k && t < s; y++) t += y * y;

        if (t == s) return true;
    }

    return false;
}

void thu(int i, long long tong) {
    if (i == n) {
        if (tong > dapAn && laKChinhPhuong(tong)) dapAn = tong;
        return;
    }

    thu(i + 1, tong);
    thu(i + 1, tong + a[i]);
}

int main() {
    cin >> n >> k;
    for (int i = 0; i < n; i++) cin >> a[i];

    thu(0, 0);
    cout << dapAn << endl;

    return 0;
}
