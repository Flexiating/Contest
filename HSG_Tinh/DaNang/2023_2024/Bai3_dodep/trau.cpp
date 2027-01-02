// Lời giải trâu: xoay hàng thật và cộng lại từ đầu, O(n * q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n);
    for (long long &x : a) cin >> x;

    while (q--) {
        int loai;
        cin >> loai;

        if (loai == 1) {
            int i;
            long long x;
            cin >> i >> x;
            a[i - 1] = x;

            cout << accumulate(a.begin(), a.end(), 0LL) << '\n';
        } else {
            int k;
            cin >> k;
            rotate(a.begin(), a.end() - k, a.end());
        }
    }

    return 0;
}
