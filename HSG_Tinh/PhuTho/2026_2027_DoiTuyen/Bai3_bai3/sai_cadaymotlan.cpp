// Sai: chỉ tính chi phí của cả dãy.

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
        long long v = a[n - 1], s = 0;
        for (int l = n - 2; l >= 0; l--) {
            long long c = (a[l] + v - 1) / v;
            s += c - 1, v = a[l] / c;
        }
        cout << s % 998244353 << '\n';
    }
    return 0;
}
