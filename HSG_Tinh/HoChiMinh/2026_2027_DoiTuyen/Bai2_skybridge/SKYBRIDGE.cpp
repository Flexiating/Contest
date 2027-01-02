// Cầu nối các toà nhà - O(M log M)
//
// Chỉ các tầng có cầu, tầng xuất phát và tầng đích là quan trọng. Mỗi cặp
// (toà nhà, tầng) như vậy là một đỉnh.
//   - Hai tầng quan trọng kề nhau trong cùng toà nối với nhau, trọng số là
//     số tầng chênh lệch.
//   - Hai đầu của một cây cầu nối với nhau, trọng số 0.
// Đồ thị có không quá 2M + 2 đỉnh, chạy Dijkstra.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n, m;
    cin >> n >> m;

    int s, t, tangS, tangT;
    cin >> s >> t >> tangS >> tangT;

    vector<array<int, 3>> cau(m);
    vector<pair<int, int>> dinh = {{s, tangS}, {t, tangT}};

    for (auto &[u, v, c] : cau) {
        cin >> u >> v >> c;

        dinh.push_back({u, c});
        dinh.push_back({v, c});
    }

    sort(dinh.begin(), dinh.end());
    dinh.erase(unique(dinh.begin(), dinh.end()), dinh.end());

    auto so = [&](int toa, int tang) {
        return int(lower_bound(dinh.begin(), dinh.end(), make_pair(toa, tang)) - dinh.begin());
    };

    int soDinh = dinh.size();
    vector<vector<pair<int, int>>> ke(soDinh);

    auto noi = [&](int a, int b, int w) {
        ke[a].push_back({b, w});
        ke[b].push_back({a, w});
    };

    for (int i = 0; i + 1 < soDinh; i++) {
        if (dinh[i].first == dinh[i + 1].first) {
            noi(i, i + 1, dinh[i + 1].second - dinh[i].second);
        }
    }

    for (auto [u, v, c] : cau) noi(so(u, c), so(v, c), 0);

    vector<long long> d(soDinh, LLONG_MAX);
    priority_queue<pair<long long, int>, vector<pair<long long, int>>, greater<>> hang;

    int dau = so(s, tangS), cuoi = so(t, tangT);

    d[dau] = 0;
    hang.push({0, dau});

    while (!hang.empty()) {
        auto [du, u] = hang.top();
        hang.pop();

        if (du > d[u]) continue;

        for (auto [v, w] : ke[u]) {
            if (du + w < d[v]) {
                d[v] = du + w;
                hang.push({d[v], v});
            }
        }
    }

    cout << d[cuoi] << '\n';

    return 0;
}
