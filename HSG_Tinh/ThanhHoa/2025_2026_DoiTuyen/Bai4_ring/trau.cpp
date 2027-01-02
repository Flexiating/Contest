// Trâu: sau mỗi cạnh, duyệt lại mọi thành phần liên thông, O(M (N + M))

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<int>> ke(n + 1);

    while (m--) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v);
        ke[v].push_back(u);

        vector<bool> tham(n + 1, false);
        int dem = 0;

        for (int s = 1; s <= n; s++) {
            if (tham[s]) continue;

            bool vong = true;
            vector<int> q = {s};
            tham[s] = true;

            for (size_t i = 0; i < q.size(); i++) {
                if (ke[q[i]].size() != 2) vong = false;

                for (int t : ke[q[i]]) {
                    if (!tham[t]) {
                        tham[t] = true;
                        q.push_back(t);
                    }
                }
            }

            dem += vong;
        }

        cout << dem << '\n';
    }

    return 0;
}
