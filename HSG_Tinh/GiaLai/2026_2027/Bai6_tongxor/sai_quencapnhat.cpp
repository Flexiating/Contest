// Sai: bỏ qua các thao tác thay đổi giá trị.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;
    vector<array<int, 27>> s(n + 2);
    int p = 0;
    for (int i = 0; i <= n; i++) {
        int a = 0;
        if (i) cin >> a;
        p ^= a;
        for (int b = 0; b < 27; b++) s[i + 1][b] = s[i][b] + (p >> b & 1);
    }

    while (m--) {
        int t, l, r;
        cin >> t >> l >> r;
        if (t == 1) continue;
        long long tong = 0;
        for (int b = 0; b < 27; b++) {
            long long mot = s[r + 1][b] - s[l - 1][b];
            tong += mot * (r - l + 2 - mot) << b;
        }
        cout << tong << '\n';
    }
    return 0;
}
