// Sai: chỉ làm lượt cuối cùng có chứa thẻ m, trên dãy ban đầu.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, m, v = 0;
    cin >> n >> q >> m;
    vector<int> s(n + 1);
    for (int i = 1, p; i <= n; i++) cin >> p, s[i] = s[i - 1] + (p < m), v = p == m ? i : v;
    while (q--) {
        int l, r;
        cin >> l >> r;
        if (v < l || v > r) continue;
        int h = s[r] - s[l - 1] + 1, d = r - l + 1;
        v = h <= (d + 1) / 2 ? l + 2 * h - 2 : l + 2 * (d - h) + 1;
    }
    cout << v << '\n';
    return 0;
}
