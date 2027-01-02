// Sai: lấy chênh lệch giữa số phao đỏ và số phao xanh của cả đoạn.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string s;
    cin >> n >> q >> s;

    vector<int> p(n + 1, 0);
    for (int i = 1; i <= n; i++) p[i] = p[i - 1] + (s[i - 1] == 'R' ? 1 : -1);

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << max(1, abs(p[r] - p[l - 1])) << '\n';
    }

    return 0;
}
