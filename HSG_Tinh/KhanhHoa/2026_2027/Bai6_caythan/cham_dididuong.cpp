// Chậm: quy hoạch động dọc theo đường đi của từng câu hỏi, O(N * Q).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;

    vector<long long> a(n + 1), b(n + 1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n; i++) cin >> b[i];

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<int> cha(n + 1, 0), sau(n + 1, 0), ds = {1};

    for (int i = 0; i < n; i++)
        for (int v : ke[ds[i]])
            if (v != cha[ds[i]]) {
                cha[v] = ds[i];
                sau[v] = sau[ds[i]] + 1;
                ds.push_back(v);
            }

    const long long AM = LLONG_MIN / 2;

    while (q--) {
        int u, v;
        cin >> u >> v;

        vector<int> len, xuong;

        while (u != v) {
            if (sau[u] >= sau[v]) {
                len.push_back(u);
                u = cha[u];
            } else {
                xuong.push_back(v);
                v = cha[v];
            }
        }

        len.push_back(u);
        len.insert(len.end(), xuong.rbegin(), xuong.rend());

        array<long long, 7> f;
        f.fill(AM);
        f[3] = 0;

        for (int x : len) {
            array<long long, 7> g;
            g.fill(AM);
            for (int s = 1; s <= 5; s++) g[s] = max(f[s - 1] + a[x], f[s + 1] + b[x]);
            f = g;
        }

        cout << *max_element(f.begin(), f.end()) << '\n';
    }

    return 0;
}
