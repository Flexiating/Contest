// Sai: luôn ghép đôi ngay khi được, không để lại nửa chuyến cho các đỉnh phía trên.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;

    vector<long long> p(n + 1), mo(n + 1, 0);
    for (int i = 1; i <= n; i++) cin >> p[i];

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> cha(n + 1, 0), thuTu = {1};

    for (int i = 0; i < n; i++)
        for (int v : ke[thuTu[i]])
            if (v != cha[thuTu[i]]) {
                cha[v] = thuTu[i];
                thuTu.push_back(v);
            }

    long long dapAn = 0;

    for (int i = n - 1; i >= 0; i--) {
        int v = thuTu[i];
        long long s = 0, lon = 0;

        for (int c : ke[v]) {
            if (c == cha[v]) continue;
            s += mo[c];
            lon = max(lon, mo[c]);
        }

        if (s <= p[v]) {
            dapAn += p[v] - s;
            mo[v] = p[v];
        } else {
            long long ghep = min({s / 2, s - lon, s - p[v]});
            dapAn -= ghep;
            mo[v] = s - 2 * ghep;
        }
    }

    cout << dapAn << endl;

    return 0;
}
