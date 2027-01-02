// Sai: kí tự ở tổ tiên chung được dùng cho cả hai phía.

#include <bits/stdc++.h>
using namespace std;

const int MAXN = 150005;

int gan[MAXN][26], cha[18][MAXN], sau[MAXN];
vector<int> ke[MAXN];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    string chu;
    cin >> n >> q >> chu;

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> thuTu = {1};
    sau[1] = 1;

    for (size_t i = 0; i < thuTu.size(); i++) {
        int u = thuTu[i];
        memcpy(gan[u], gan[cha[0][u]], sizeof(gan[u]));
        gan[u][chu[u - 1] - 'a'] = u;
        for (int j = 1; j < 18; j++) cha[j][u] = cha[j - 1][cha[j - 1][u]];

        for (int v : ke[u]) {
            if (v == cha[0][u]) continue;
            cha[0][v] = u;
            sau[v] = sau[u] + 1;
            thuTu.push_back(v);
        }
    }

    while (q--) {
        int u, v;
        string a;
        cin >> u >> v >> a;

        int x = u, y = v;
        if (sau[x] < sau[y]) swap(x, y);
        for (int j = 17; j >= 0; j--) if (sau[x] - (1 << j) >= sau[y]) x = cha[j][x];
        for (int j = 17; j >= 0; j--) if (cha[j][x] != cha[j][y]) x = cha[j][x], y = cha[j][y];
        int z = x == y ? x : cha[0][x];

        int L = a.size(), dau = 0, cuoi = 0;

        for (int t = u; dau < L; dau++) {
            t = gan[t][a[dau] - 'a'];
            if (sau[t] < sau[z]) break;
            t = cha[0][t];
        }

        for (int t = v; cuoi < L; cuoi++) {
            t = gan[t][a[L - 1 - cuoi] - 'a'];
            if (sau[t] < sau[z]) break;
            t = cha[0][t];
        }

        cout << (dau + cuoi >= L ? "YES" : "NO") << '\n';
    }

    return 0;
}
