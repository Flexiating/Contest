// Sai: mỗi trạm chỉ có một trạng thái, nên có khi trả tiền đổi màu một đường hai lần.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<array<int, 3>>> ke(n + 1);
    vector<map<int, long long>> tong(n + 1);

    while (m--) {
        int u, v, c, a;
        cin >> u >> v >> c >> a;
        ke[u].push_back({v, c, a});
        ke[v].push_back({u, c, a});
        tong[u][c] += a;
        tong[v][c] += a;
    }

    vector<long long> d(n + 1, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;

    d[1] = 0;
    hang.push({0, 1});

    while (!hang.empty()) {
        auto [giaTri, u] = hang.top();
        hang.pop();

        if (giaTri != d[u]) continue;

        for (auto [v, c, a] : ke[u]) {
            long long moi = giaTri + min<long long>(a, tong[u][c] - a);

            if (moi < d[v]) {
                d[v] = moi;
                hang.push({moi, v});
            }
        }
    }

    cout << (d[n] == LLONG_MAX ? -1 : d[n]) << endl;

    return 0;
}
