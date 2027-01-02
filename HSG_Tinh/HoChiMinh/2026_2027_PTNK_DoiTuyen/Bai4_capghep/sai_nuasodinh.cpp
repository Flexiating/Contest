// SAI: lấy một nửa số đỉnh của thành phần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, q;
    cin >> n;
    vector<set<int>> k(n + 1);
    for (int u = 1, d, v; u <= n; u++) for (cin >> d; d--; ) cin >> v, k[u].insert(v);
    cin >> q;
    while (q--) {
        int l, u, v;
        cin >> l >> u;
        if (l == 1) { cin >> v; if (k[u].erase(v)) k[v].erase(u); else k[u].insert(v), k[v].insert(u); continue; }
        vector<pair<int, int>> s = {{u, 0}};
        for (size_t i = 0; i < s.size(); i++) { auto [x, p] = s[i]; for (int y : k[x]) if (y != p) s.push_back({y, x}); }
        cout << s.size() / 2 << '\n';
    }
}
