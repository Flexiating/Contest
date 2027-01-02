// SAI: luôn sang cấu hình gần nhất chưa qua.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m, kq = 0;
    cin >> n >> m;
    vector<string> s(m);
    for (auto &x : s) cin >> x;
    string o(n, '0');
    vector<int> x(m);
    auto d = [&](const string &a, const string &b) { int t = 0; for (int i = 0; i < n; i++) { int l = abs(a[i] - b[i]); t += min(l, 10 - l); } return t; };
    for (int b = 1; b < m; b++) {
        int c = -1;
        for (int i = 0; i + 1 < m; i++) if (!x[i] && (c < 0 || d(o, s[i]) < d(o, s[c]))) c = i;
        kq += d(o, s[c]), x[c] = 1, o = s[c];
    }
    cout << kq + d(o, s[m - 1]) << '\n';
}
