// Chậm: với mỗi thành phố x ở bước k, duyệt cả cây để cộng khoảng cách, O(n^2).

#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<int> a(n + 1);
    vector<long long> so(m + 2, 0);

    for (int i = 1; i <= n; i++) {
        cin >> a[i];
        if ((a[i] == 1 && i != 1) || (a[i] == m && i != n)) a[i] = 0;
        so[a[i]]++;
    }

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    vector<long long> dau(m + 3, 1), cuoi(m + 3, 1), chang(m + 1, 0);
    for (int k = 1; k <= m; k++) dau[k] = dau[k - 1] * so[k] % MOD;
    for (int k = m; k >= 1; k--) cuoi[k] = cuoi[k + 1] * so[k] % MOD;

    for (int x = 1; x <= n; x++) {
        if (a[x] == 0 || a[x] == m) continue;

        vector<int> d(n + 1, -1), q = {x};
        d[x] = 0;

        for (int i = 0; i < (int)q.size(); i++) {
            int u = q[i];
            if (a[u] == a[x] + 1) chang[a[x]] += d[u];

            for (int v : ke[u])
                if (d[v] < 0) {
                    d[v] = d[u] + 1;
                    q.push_back(v);
                }
        }
    }

    long long kq = 0;
    for (int k = 1; k < m; k++) kq = (kq + chang[k] % MOD * (dau[k - 1] * cuoi[k + 2] % MOD)) % MOD;

    cout << kq << endl;

    return 0;
}
