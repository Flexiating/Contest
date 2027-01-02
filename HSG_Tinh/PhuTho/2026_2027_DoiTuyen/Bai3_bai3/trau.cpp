// Trâu: tính riêng từng đoạn bằng tham lam từ phải sang trái, O(n^2).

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
                s += c - 1, v = a[l] / c;
                kq = (kq + s) % 998244353;
            }
        }
        cout << kq << '\n';
    }
    return 0;
}
