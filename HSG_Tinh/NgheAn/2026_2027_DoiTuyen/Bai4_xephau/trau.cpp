// Lời giải trâu: với mỗi truy vấn, kiểm tra mọi cặp hậu trong đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m;

    vector<int> x(n + 1), y(n + 1);
    for (int i = 1; i <= n; i++) cin >> x[i] >> y[i];

    cin >> q;

    while (q--) {
        int l, r;
        cin >> l >> r;

        bool hopLe = true;

        for (int j = l; j <= r; j++)
            for (int k = j + 1; k <= r; k++)
                if (x[j] == x[k] || y[j] == y[k] || abs(x[j] - x[k]) == abs(y[j] - y[k]))
                    hopLe = false;

        cout << (hopLe ? "Yes" : "No") << '\n';
    }

    return 0;
}
