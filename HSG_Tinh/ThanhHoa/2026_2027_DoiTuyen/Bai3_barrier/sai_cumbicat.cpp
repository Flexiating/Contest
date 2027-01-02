// Sai: không đếm cụm bị cắt ngang ở đầu đoạn hỏi.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, C;
    cin >> n >> q >> C;

    vector<int> a(n + 1, INT_MIN);
    for (int i = 1; i <= n; i++) cin >> a[i];

    while (q--) {
        int loai, l, r;
        cin >> loai >> l >> r;

        if (loai == 1) {
            int h;
            cin >> h;

            for (int i = l; i <= r; i++) a[i] = min(a[i], h);
            continue;
        }

        long long tong = 0;
        int lon = 0, soCum = 0;

        for (int i = l; i <= r; i++) {
            tong += a[i];
            lon = max(lon, a[i]);
            if (a[i] >= C && a[i - 1] < C) soCum++;
        }

        cout << (loai == 2 ? tong : loai == 3 ? lon : soCum) << '\n';
    }

    return 0;
}
