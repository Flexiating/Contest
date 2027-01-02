// Lời giải trâu: với mỗi truy vấn, thử mọi cặp trong đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n;

    vector<int> a(n + 1), x(n + 1), y(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i] >> x[i] >> y[i];

    cin >> q;

    while (q--) {
        int l, r, kq = -1;
        cin >> l >> r;

        for (int i = l; i <= r; i++) {
            for (int j = i + 1; j <= r; j++) {
                int d = j - i;
                if (x[i] <= d && d <= y[i] && x[j] <= d && d <= y[j]) kq = max(kq, abs(a[i] - a[j]));
            }
        }

        cout << kq << '\n';
    }

    return 0;
}
