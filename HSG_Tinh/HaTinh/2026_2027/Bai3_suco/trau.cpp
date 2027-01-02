// Trâu: với mỗi truy vấn, loang từ u mà không đi qua w, O(q * (n + m)).

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m, q;
    cin >> n >> m >> q;

    vector<vector<int>> ke(n + 1);
    while (m--) {
        int u, v;
        cin >> u >> v;
        ke[u].push_back(v), ke[v].push_back(u);
    }

    while (q--) {
        int u, v, w, k;
        cin >> u >> v >> w >> k;

        if (u == w || v == w) {
            cout << "0\n";
            continue;
        }

        vector<bool> tham(n + 1);
        vector<int> hang = {u};
        tham[u] = true;
        for (size_t i = 0; i < hang.size(); i++) {
            for (int b : ke[hang[i]]) if (b != w && !tham[b]) tham[b] = true, hang.push_back(b);
        }

        if (!tham[v]) cout << "0\n";
        else if (k == 0) cout << "1\n";
        else {
            int ketQua = 0;
            for (int i = 1; i <= n && !ketQua; i++) if (tham[i] && --k == 0) ketQua = i;
            cout << ketQua << '\n';
        }
    }

    return 0;
}
