// Chậm: dùng mặt nạ nhưng vẫn thử mọi đoạn cuối, O(n * (R - L)).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, l, r;
    string s;
    cin >> n >> l >> r >> s;

    vector<int> a(n + 1, 1e9), c(n + 1, -1), b(n + 1, 1e9), p(n + 1);
    a[0] = b[0] = 0;
    for (int i = 1; i <= n; i++) {
        p[i] = p[i - 1] ^ 1 << (s[i - 1] - 'a');
        for (int j = max(0, i - r); j <= i - l; j++) {
            int x = p[i] ^ p[j];
            if (x & (x - 1)) continue;
            int v = (c[j] == x ? b[j] : a[j]) + 1;
            if (v >= 1e9) continue;
            if (x == c[i]) a[i] = min(a[i], v);
            else if (v < a[i]) b[i] = a[i], a[i] = v, c[i] = x;
            else b[i] = min(b[i], v);
        }
    }

    cout << (a[n] >= 1e9 ? -1 : a[n]) << '\n';
    return 0;
}
