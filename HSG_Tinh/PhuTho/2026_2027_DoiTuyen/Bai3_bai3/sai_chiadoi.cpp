// Sai: tách số thành các phần bằng giá trị đứng sau và một phần dư, nên phần nhỏ nhất quá nhỏ.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (int &x : a) cin >> x;
        long long kq = 0;
        for (int r = 0; r < n; r++) {
            long long v = a[r], s = 0;
            for (int l = r - 1; l >= 0; l--) {
                long long c = (a[l] + v - 1) / v;
                s += c - 1, v = a[l] % v ? a[l] % v : min<long long>(v, a[l]);
                kq = (kq + s) % 998244353;
            }
        }
        cout << kq << '\n';
    }
    return 0;
}
