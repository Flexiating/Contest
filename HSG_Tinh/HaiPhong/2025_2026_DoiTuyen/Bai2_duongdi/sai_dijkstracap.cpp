// Sai: chạy Dijkstra một lần với nhãn là cặp (nguy hiểm, tổng). Mỗi đỉnh chỉ giữ cặp nhỏ
// nhất, nhưng đường nguy hiểm hơn ở giữa chừng có thể cho kết quả tốt hơn ở cuối.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    vector<vector<array<long long, 3>>> ke(n + 1);

    while (m--) {
        long long u, v, p, w;
        cin >> u >> v >> p >> w;
        ke[u].push_back({v, p, w});
        ke[v].push_back({u, p, w});
    }

    typedef pair<long long, long long> Nhan;
    vector<Nhan> d(n + 1, {LLONG_MAX, LLONG_MAX});
    priority_queue<pair<Nhan, int>, vector<pair<Nhan, int>>, greater<>> hang;

    d[1] = {0, 0};
    hang.push({d[1], 1});

    while (!hang.empty()) {
        auto [nhan, u] = hang.top();
        hang.pop();

        if (nhan != d[u]) continue;

        for (auto [v, p, w] : ke[u]) {
            Nhan moi = {max(nhan.first, p), nhan.second + w};

            if (moi < d[v]) {
                d[v] = moi;
                hang.push({moi, (int)v});
            }
        }
    }

    cout << d[n].first << ' ' << d[n].second << endl;

    return 0;
}
