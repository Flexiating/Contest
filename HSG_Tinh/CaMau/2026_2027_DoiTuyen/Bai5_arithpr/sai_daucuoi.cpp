// SAI: chỉ xét khách sạn rẻ nhất ngày đầu và khách sạn tăng giá chậm nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n;
    vector<long long> a(n + 1), d(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i] >> d[i];
    cin >> q;
    while (q--) {
        long long l, r, k;
        cin >> l >> r >> k;
        int x = l, y = l;
        for (int i = l; i <= r; i++) { if (a[i] < a[x]) x = i; if (d[i] < d[y]) y = i; }
        cout << min(a[x] + d[x] * (k - 1), a[y] + d[y] * (k - 1)) << '\n';
    }
}
