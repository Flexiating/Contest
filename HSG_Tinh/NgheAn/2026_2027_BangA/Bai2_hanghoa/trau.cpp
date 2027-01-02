// Lời giải trâu: với mỗi truy vấn, cho các mã vào một tập hợp.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<int> a(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];

    while (q--) {
        int l, r;
        cin >> l >> r;

        cout << set<int>(a.begin() + l, a.begin() + r + 1).size() << '\n';
    }

    return 0;
}
