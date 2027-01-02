// Trâu: thử đặt chi nhánh mới ở mọi đỉnh, mỗi lần duyệt lại cả cây, O(n^2)

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<bool> co(n + 1, false);

    for (int i = 0; i < m; i++) {
        int p;
        cin >> p;
        co[p] = true;
    }

    vector<vector<int>> ke(n + 1);

    for (int i = 1; i < n; i++) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);
    }

    int dapAn = INT_MAX;

    for (int moi = 1; moi <= n; moi++) {
        if (co[moi]) continue;

        vector<int> d(n + 1, -1), q;

        for (int i = 1; i <= n; i++) {
            if (co[i] || i == moi) {
                d[i] = 0;
                q.push_back(i);
            }
        }

        for (size_t i = 0; i < q.size(); i++) {
            for (int v : ke[q[i]]) {
                if (d[v] < 0) {
                    d[v] = d[q[i]] + 1;
                    q.push_back(v);
                }
            }
        }

        dapAn = min(dapAn, d[q.back()]);
    }

    cout << dapAn << endl;

    return 0;
}
