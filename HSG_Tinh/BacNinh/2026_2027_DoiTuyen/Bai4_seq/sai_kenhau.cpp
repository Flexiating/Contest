// Sai: chỉ kiểm tra hai số đứng cạnh nhau.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<int> a(n + 1), s(n + 1);
    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        s[i] = s[i - 1] + (i > 1 && __gcd(a[i], a[i - 1]) > 1);
    }

    while (q--) {
        int l, r;
        cin >> l >> r;
        cout << s[r] - s[l] + 1 << '\n';
    }
    return 0;
}
