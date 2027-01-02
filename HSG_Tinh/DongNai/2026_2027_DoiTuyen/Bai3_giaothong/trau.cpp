// Mạng lưới giao thông - lời giải trâu O(N^2): bỏ hai đầu của từng cạnh rồi duyệt.

#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, kq = 0;
    cin >> n;
    vector<pair<int, int>> e(n);
    vector<vector<int>> ke(n + 1);
    for (auto &[u, v] : e) cin >> u >> v, ke[u].push_back(v), ke[v].push_back(u);

    for (auto [u, v] : e) {
        vector<int> x(n + 1, 0);
        x[u] = x[v] = 1;
        int tp = 0;

        for (int i = 1; i <= n; i++) if (!x[i]) {
            tp++;
            vector<int> q = {i};
            x[i] = 1;
            while (!q.empty()) {
                int a = q.back();
                q.pop_back();
                for (int b : ke[a]) if (!x[b]) x[b] = 1, q.push_back(b);
            }
        }

        kq += tp >= 2;
    }

    cout << kq << '\n';
}
