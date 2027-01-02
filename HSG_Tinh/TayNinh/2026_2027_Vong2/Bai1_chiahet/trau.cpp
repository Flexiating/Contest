// Số chia hết - lời giải trâu O(N * Q): nhân dần rồi lấy dư cho X.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q, dem = 0;
    cin >> n;
    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    cin >> q;

    while (q--) {
        long long x, l, r;
        cin >> x >> l >> r;

        long long t = 1 % x;
        for (int i = l; i <= r; i++) t = t * a[i] % x;

        dem += t == 0;
    }

    cout << dem << '\n';
}
