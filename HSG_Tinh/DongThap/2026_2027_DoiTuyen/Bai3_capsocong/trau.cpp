// Cấp số cộng trên đoạn - lời giải trâu O(N * Q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n >> q;
    vector<long long> a(n + 1), b(n + 1);
    vector<int> kq(n + 1, -1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    for (int k = 1; k <= q; k++) {
        long long l, r, x, y;
        cin >> l >> r >> x >> y;
        for (int j = l; j <= r; j++) { a[j] += x + (j - l) * y; if (kq[j] < 0 && a[j] >= b[j]) kq[j] = k; }
    }

    for (int i = 1; i <= n; i++) cout << kq[i] << ' ';
    cout << '\n';
}
