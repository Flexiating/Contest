// Sai: luôn đặt chi nhánh mới ở phường xa các chi nhánh cũ nhất.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> nguon(m);
    for (int &p : nguon) cin >> p;

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    auto loang = [&](vector<int> q) {
        vector<int> d(n + 1, -1);
        for (int x : q) d[x] = 0;

        for (size_t i = 0; i < q.size(); i++)
            for (int v : ke[q[i]])
                if (d[v] < 0) d[v] = d[q[i]] + 1, q.push_back(v);

        return make_pair(q.back(), d[q.back()]);
    };

    nguon.push_back(m == 0 ? 1 : loang(nguon).first);
    cout << loang(nguon).second << endl;

    return 0;
}
