// Sai: chỉ sửa phần tử đầu tiên bị giảm, không nâng tiếp các phần tử đứng sau nó.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, t;
    cin >> n >> t;

    vector<long long> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    int q;
    cin >> q;

    while (q--) {
        int loai;
        cin >> loai;

        if (loai == 1) {
            long long l, r, x;
            cin >> l >> r >> x;
            for (int i = l; i <= r; i++) a[i] += x;
        } else if (loai == 2) {
            for (int i = n; i >= 2; i--) a[i] = max(a[i], a[i - 1]);
        } else {
            int l, r;
            cin >> l >> r;
            long long tong = 0;
            for (int i = l; i <= r; i++) tong += a[i];
            cout << tong << '\n';
        }
    }

    return 0;
}
