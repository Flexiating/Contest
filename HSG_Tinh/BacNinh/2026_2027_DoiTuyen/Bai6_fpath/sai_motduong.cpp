// Sai: với mỗi nơi chỉ giữ một đường đi ngắn nhất tìm thấy đầu tiên.

#include <bits/stdc++.h>
using namespace std;

int n, m, k;
vector<pair<int, int>> ke[200005];
bool can[200005];
long long d[200005];

vector<int> chay(int s) {
    vector<int> dem(n + 1);
    fill(d, d + n + 1, 4e18);
    set<pair<long long, int>> h = {{d[s] = 0, s}};
    while (!h.empty()) {
        auto [x, u] = *h.begin();
        h.erase(h.begin());
        dem[u] += can[u];
        for (auto [v, w] : ke[u]) if (x + w < d[v]) h.erase({d[v], v}), d[v] = x + w, dem[v] = dem[u], h.insert({d[v], v});
    }
    return dem;
}

int main() {
    scanf("%d %d %d", &n, &m, &k);
    vector<int> a(k);
    for (int &u : a) scanf("%d", &u), can[u] = true;
    while (m--) {
        int u, v, w;
        scanf("%d %d %d", &u, &v, &w);
        ke[u].push_back({v, w}), ke[v].push_back({u, w});
    }
    auto xa = [&] { return *max_element(a.begin(), a.end(), [](int x, int y) { return d[x] < d[y]; }); };
    chay(a[0]);
    auto f = chay(xa());
    auto g = chay(xa());
    vector<int> kq;
    for (int i = 1; i <= n; i++) if (f[i] == k || g[i] == k) kq.push_back(i);
    printf("%d\n", (int)kq.size());
    for (int y : kq) printf("%d ", y);
    return 0;
}
