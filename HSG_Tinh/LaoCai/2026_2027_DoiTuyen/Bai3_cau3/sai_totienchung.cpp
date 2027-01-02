// Sai: luôn tập trung ở tổ tiên chung của mọi đội.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, q;
    cin >> n >> q;
    vector<vector<pair<int, int>>> ke(n + 1);
    for (int i = 1, u, v, w; i < n; i++) cin >> u >> v >> w, ke[u].push_back({v, w}), ke[v].push_back({u, w});
    vector<int> cha(n + 1), sau(n + 1), tt = {1};
    vector<long long> xa(n + 1);
    for (int i = 0; i < (int)tt.size(); i++) for (auto [v, w] : ke[tt[i]]) if (v != cha[tt[i]]) {
        cha[v] = tt[i], sau[v] = sau[tt[i]] + 1, xa[v] = xa[tt[i]] + w, tt.push_back(v);
    }
    while (q--) {
        int k, c = 0;
        cin >> k;
        long long s = 0;
        for (int i = 0, x; i < k; i++) {
            cin >> x;
            s += xa[x];
            if (!c) c = x;
            while (c != x) sau[c] > sau[x] ? c = cha[c] : x = cha[x];
        }
        cout << s - k * xa[c] << '\n';
    }
    return 0;
}
