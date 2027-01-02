// Sai: xoay hàng sang trái.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n);
    long long tong = 0;

    for (long long &x : a) {
        cin >> x;
        tong += x;
    }

    int dau = 0;

    while (q--) {
        int loai;
        cin >> loai;

        if (loai == 1) {
            int i;
            long long x;
            cin >> i >> x;

            int thuc = (dau + i - 1) % n;
            tong += x - a[thuc];
            a[thuc] = x;

            cout << tong << '\n';
        } else {
            int k;
            cin >> k;
            dau = (dau + k) % n;
        }
    }

    return 0;
}
