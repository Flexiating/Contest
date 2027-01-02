// Sai: xếp thẻ lớn nhất trước rồi mới tới thẻ nhỏ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q, m;
    cin >> n >> q >> m;
    vector<int> p(n);
    for (int &x : p) cin >> x;
    while (q--) {
        int l, r;
        cin >> l >> r;
        vector<int> b(p.begin() + l - 1, p.begin() + r);
        sort(b.begin(), b.end());
        int x = 0, y = b.size() - 1;
        for (int i = l - 1; i < r; i++) p[i] = (i - l + 1) % 2 ? b[x++] : b[y--];
    }
    cout << find(p.begin(), p.end(), m) - p.begin() + 1 << '\n';
    return 0;
}
