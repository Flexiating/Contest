// Lời giải trâu: với mỗi truy vấn, tính lại giá phải trả của từng ngày.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    cin >> q;

    while (q--) {
        int l, r, x, dem = 0, gia = INT_MAX;
        cin >> l >> r >> x;

        for (int i = 1; i <= r; i++) {
            gia = min(gia, a[i]);
            if (i >= l && gia == x) dem++;
        }

        cout << dem << '\n';
    }

    return 0;
}
