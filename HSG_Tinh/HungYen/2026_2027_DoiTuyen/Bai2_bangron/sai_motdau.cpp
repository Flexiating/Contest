// Sai: với mỗi vị trí chỉ nhớ một dấu cuối tốt nhất, không nhớ phương án có dấu khác.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, l, r;
    string s;
    cin >> n >> l >> r >> s;

    vector<int> f(n + 1, 1e9), c(n + 1, -1), p(n + 1);
    f[0] = 0;
    for (int i = 0; i < n; i++) p[i + 1] = p[i] ^ 1 << (s[i] - 'a');
    unordered_map<int, vector<int>> vt;
    for (int i = 1; i <= n; i++) {
        if (i >= l && f[i - l] < 1e9) vt[p[i - l]].push_back(i - l);
        for (int d = 0; d < 27; d++) {
            auto it = vt.find(p[i] ^ (d < 26 ? 1 << d : 0));
            if (it == vt.end()) continue;
            auto &v = it->second;
            for (int t = lower_bound(v.begin(), v.end(), i - r) - v.begin(), dem = 0; t < (int)v.size() && dem < 50; t++, dem++) {
                if (c[v[t]] != d && f[v[t]] + 1 < f[i]) f[i] = f[v[t]] + 1, c[i] = d;
            }
        }
    }

    cout << (f[n] >= 1e9 ? -1 : f[n]) << '\n';
    return 0;
}
