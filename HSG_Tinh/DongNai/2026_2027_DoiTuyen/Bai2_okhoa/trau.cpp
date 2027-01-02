// Ổ khoá số - lời giải trâu O(M! * M): thử mọi thứ tự.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    vector<string> s(m);
    for (auto &x : s) cin >> x;

    auto d = [&](const string &a, const string &b) {
        int t = 0;
        for (int i = 0; i < n; i++) t += min((a[i] - b[i] + 10) % 10, (b[i] - a[i] + 10) % 10);
        return t;
    };

    vector<vector<int>> c(m, vector<int>(m));
    vector<int> dau(m), p(m - 1);
    for (int i = 0; i < m; i++) { dau[i] = d(string(n, '0'), s[i]); for (int j = 0; j < m; j++) c[i][j] = d(s[i], s[j]); }
    iota(p.begin(), p.end(), 0);

    int kq = 1e9;

    do {
        int t = 0, o = -1;
        for (int i : p) t += o < 0 ? dau[i] : c[o][i], o = i;
        t += o < 0 ? dau[m - 1] : c[o][m - 1];
        kq = min(kq, t);
    } while (next_permutation(p.begin(), p.end()));

    cout << kq << '\n';
}
