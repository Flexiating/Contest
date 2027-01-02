// Trâu: f[i][d] = số đoạn ít nhất của i kí tự đầu khi đoạn cuối mang dấu d, thử mọi đoạn cuối, O(n * R * 27).

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, l, r;
    string s;
    cin >> n >> l >> r >> s;

    vector<array<int, 28>> f(n + 1);
    for (auto &x : f) x.fill(1e9);
    f[0][27] = 0;

    for (int i = 1; i <= n; i++) {
        int dem[26] = {}, le = 0;
        for (int j = i - 1; j >= 0 && i - j <= r; j--) {
            le += ++dem[s[j] - 'a'] % 2 ? 1 : -1;
            if (i - j < l || le > 1) continue;

            int d = 26;
            for (int c = 0; c < 26; c++) if (dem[c] % 2) d = c;
            for (int e = 0; e < 28; e++) if (e != d) f[i][d] = min(f[i][d], f[j][e] + 1);
        }
    }

    int kq = *min_element(f[n].begin(), f[n].end());
    cout << (kq >= 1e9 ? -1 : kq) << '\n';
    return 0;
}
